#include "window.h"
#include "database/database.h"
#include "fitness/queries.h"

#include <QDate>
#include <QFormLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

FitnessWindow::FitnessWindow(Database& db) : database(db) {
    setWindowTitle("Фитнес-клуб");
    resize(1020, 620);
    setMinimumSize(820, 500);

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(18, 18, 18, 18);
    layout->setSpacing(18);

    operations = new QListWidget(this);
    operations->setFixedWidth(250);
    operations->addItems({
        "Расписание на дату", "Участники занятия",
        "Действующие абонементы", "Клиенты без записей",
        "Количество записей", "Занятия с минимумом записей",
        "Скоро истекающие абонементы", "Добавить клиента",
        "Изменить телефон", "Отменить запись"
    });
    operations->setSpacing(4);
    layout->addWidget(operations);

    auto* right = new QVBoxLayout;
    right->setSpacing(12);
    layout->addLayout(right, 1);

    title = new QLabel(this);
    QFont font = title->font();
    font.setPointSize(21);
    font.setBold(true);
    title->setFont(font);
    right->addWidget(title);

    auto* connection = new QLabel("База данных: " + QString::fromUtf8(database.name()), this);
    right->addWidget(connection);

    auto* form = new QFormLayout;
    for (int i = 0; i < 2; ++i) {
        labels[i] = new QLabel(this);
        fields[i] = new QLineEdit(this);
        labels[i]->setBuddy(fields[i]);
        form->addRow(labels[i], fields[i]);
        connect(fields[i], &QLineEdit::returnPressed, this, &FitnessWindow::execute);
    }
    right->addLayout(form);

    auto* button = new QPushButton("Выполнить", this);
    right->addWidget(button, 0, Qt::AlignLeft);
    connect(button, &QPushButton::clicked, this, &FitnessWindow::execute);

    table = new QTableWidget(this);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setAlternatingRowColors(true);
    table->verticalHeader()->hide();
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    table->horizontalHeader()->setStretchLastSection(true);
    right->addWidget(table, 1);

    status = new QLabel(this);
    status->setWordWrap(true);
    right->addWidget(status);

    connect(operations, &QListWidget::currentRowChanged, this, &FitnessWindow::choose_operation);
    operations->setCurrentRow(0);
    execute();
}

void FitnessWindow::show_field(int index, const QString& label, const QString& example) {
    labels[index]->setText(label);
    labels[index]->show();
    fields[index]->setPlaceholderText(example);
    fields[index]->show();
}

void FitnessWindow::choose_operation(int row) {
    if (row < 0) {
        return;
    }
    title->setText(operations->item(row)->text());
    table->clear();
    table->setRowCount(0);
    table->setColumnCount(0);
    status->setText("Укажи параметры, если они нужны, и нажми «Выполнить».");

    for (int i = 0; i < 2; ++i) {
        labels[i]->hide();
        fields[i]->clear();
        fields[i]->hide();
    }

    switch (row + 1) {
        case 1:
            show_field(0, "Дата", "ГГГГ-ММ-ДД, пустое поле — завтра");
            break;
        case 2:
            show_field(0, "Номер занятия", "Например, 1");
            break;
        case 6:
            show_field(0, "Минимум записей", "Например, 2");
            break;
        case 7:
            show_field(0, "Дней до окончания", "От 0 до 365");
            fields[0]->setText("7");
            break;
        case 8:
            show_field(0, "ФИО", "Имя и фамилия клиента");
            show_field(1, "Телефон", "+79000000000");
            break;
        case 9:
            show_field(0, "Номер клиента", "Например, 1");
            show_field(1, "Новый телефон", "+79000000000");
            break;
        case 10:
            show_field(0, "Номер клиента", "Например, 1");
            show_field(1, "Номер занятия", "Например, 1");
            break;
    }
}

bool FitnessWindow::read_value(int choice, int index, QByteArray& value) {
    QString text = fields[index]->text().trimmed();
    QString error;
    if (choice == 1) {
        if (!text.isEmpty() && !QDate::fromString(text, Qt::ISODate).isValid()) {
            error = "Введи дату в формате ГГГГ-ММ-ДД.";
        }
    } else if (choice == 8 || (choice == 9 && index == 1)) {
        if (text.isEmpty()) {
            error = "Заполни поле «" + labels[index]->text() + "».";
        }
    } else {
        bool ok;
        int number = text.toInt(&ok);
        if (choice == 7) {
            if (!ok || number < 0 || number > 365) {
                error = "Укажи число дней от 0 до 365.";
            }
        } else if (!ok || number < 1) {
            error = "Укажи целое число больше нуля.";
        }
    }

    if (!error.isEmpty()) {
        status->setText(error);
        fields[index]->setFocus();
        return false;
    }

    value = text.toUtf8();
    return true;
}

void FitnessWindow::execute() {
    int choice = operations->currentRow() + 1;
    if (choice < 1 || choice > query_count()) {
        return;
    }

    QByteArray data[2];
    const char* values[2] = {};
    int count = 0;
    for (int i = 0; i < 2; ++i) {
        if (!fields[i]->isHidden()) {
            if (!read_value(choice, i, data[i])) {
                return;
            }
            values[count] = data[i].constData();
            ++count;
        }
    }

    if (choice == 10 &&
        QMessageBox::question(this, "Отмена записи", "Отменить выбранную запись на занятие?",
                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) {
        return;
    }

    PGresult* result = database.execute(get_query(choice), count, values);
    if (result == nullptr) {
        status->setText(QString::fromUtf8(database.error()));
        return;
    }
    if (PQresultStatus(result) == PGRES_TUPLES_OK) {
        show_result(result);
    } else {
        status->setText(QString::fromUtf8(PQresultErrorMessage(result)));
    }
    PQclear(result);
}

void FitnessWindow::show_result(PGresult* result) {
    const QString headers[][4] = {
        {"Номер", "Занятие", "Начало", "Тренер"},
        {"Занятие", "Клиент"},
        {"Клиент", "Тариф", "Начало", "Окончание"},
        {"Номер", "ФИО", "Телефон"},
        {"Номер", "Занятие", "Начало", "Число записей"},
        {"Номер", "Занятие", "Начало", "Число записей"},
        {"Клиент", "Тариф", "Окончание", "Дней осталось"},
        {"Номер", "ФИО", "Телефон"},
        {"Номер", "ФИО", "Телефон"},
        {"Номер записи", "Номер клиента", "Номер занятия"}
    };
    int rows = PQntuples(result);
    int columns = PQnfields(result);
    table->clear();
    table->setRowCount(rows);
    table->setColumnCount(columns);
    for (int column = 0; column < columns; ++column) {
        table->setHorizontalHeaderItem(column, new QTableWidgetItem(
            headers[operations->currentRow()][column]));
    }

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            table->setItem(row, column, new QTableWidgetItem(
                QString::fromUtf8(PQgetvalue(result, row, column))));
        }
    }

    if (rows == 0) {
        status->setText("Подходящих строк нет.");
    } else {
        status->setText("Строк: " + QString::number(rows));
    }
}
