#ifndef LR6_WINDOW_H
#define LR6_WINDOW_H

#include <QWidget>

class Database;
class QLabel;
class QLineEdit;
class QListWidget;
class QTableWidget;

class FitnessWindow : public QWidget {
    Database& database;
    QListWidget* operations;
    QLabel* title;
    QLabel* status;
    QLabel* labels[2];
    QLineEdit* fields[2];
    QTableWidget* table;

    void choose_operation(int row);
    void show_field(int index, const QString& label, const QString& example);
    bool read_value(int choice, int index, QByteArray& value);
    void execute();
    void show_result(struct pg_result* result);

public:
    explicit FitnessWindow(Database& database);
};

#endif
