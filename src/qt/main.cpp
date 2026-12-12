#include "window.h"
#include "database/database.h"

#include <QApplication>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Фитнес-клуб");

    Database database(false);
    if (database.connected()) {
        FitnessWindow window(database);
        window.show();
        return app.exec();
    }

    if (!database.needs_password()) {
        QMessageBox::critical(nullptr, "Ошибка подключения", QString::fromUtf8(database.error()));
        return 1;
    }

    while (true) {
        bool ok;
        QString password = QInputDialog::getText(
            nullptr, "Подключение", "Пароль PostgreSQL для пользователя базы",
            QLineEdit::Password, "", &ok);
        if (!ok) {
            return 0;
        }

        QByteArray bytes = password.toUtf8();
        Database login(false, bytes.constData());
        bytes.fill('\0');
        password.fill(QChar());
        if (login.connected()) {
            FitnessWindow window(login);
            window.show();
            return app.exec();
        }
        QMessageBox::warning(nullptr, "Ошибка подключения", QString::fromUtf8(login.error()));
    }
}
