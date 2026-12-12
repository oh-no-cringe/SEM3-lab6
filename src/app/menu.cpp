#include "menu.h"
#include "database/database.h"
#include "fitness/queries.h"

#include <iostream>
#include <sstream>
#include <string>

using namespace std;

void show_menu() {
    cout << "\n1. Расписание на дату\n"
         << "2. Участники занятия\n"
         << "3. Действующие абонементы\n"
         << "4. Клиенты без записей\n"
         << "5. Число записей на занятия\n"
         << "6. Занятия с заданным минимумом записей\n"
         << "7. Абонементы, которые скоро заканчиваются\n"
         << "8. Добавить клиента\n"
         << "9. Изменить телефон клиента\n"
         << "10. Отменить запись\n"
         << "0. Выход\n"
         << "Выбор: ";
}

bool read_value(const char* prompt, string& value, bool allow_empty = false) {
    cout << prompt;
    if (!getline(cin, value)) {
        return false;
    }
    if (!allow_empty && value.find_first_not_of(" \t\r") == string::npos) {
        cout << "Введи непустое значение.\n";
        return false;
    }
    return true;
}

bool read_number(const char* prompt, int& number) {
    string line;
    if (!read_value(prompt, line)) {
        return false;
    }

    istringstream input(line);
    char extra;
    if (!(input >> number) || (input >> extra)) {
        cout << "Введи целое число.\n";
        return false;
    }
    return true;
}

bool read_positive(const char* prompt, string& value) {
    int number;
    if (!read_number(prompt, number)) {
        return false;
    }
    if (number < 1) {
        cout << "Введи число больше нуля.\n";
        return false;
    }

    value = to_string(number);
    return true;
}

int read_params(int choice, string params[]) {
    switch (choice) {
        case 1:
            if (!read_value("Дата (ГГГГ-ММ-ДД, Enter — завтра): ", params[0], true)) {
                return -1;
            }
            return 1;
        case 2:
            if (!read_positive("Номер занятия: ", params[0])) {
                return -1;
            }
            return 1;
        case 6:
            if (!read_positive("Минимум записей: ", params[0])) {
                return -1;
            }
            return 1;
        case 7: {
            int days;
            if (!read_number("Через сколько дней (0..365): ", days)) {
                return -1;
            }
            if (days < 0 || days > 365) {
                cout << "Введи число от 0 до 365.\n";
                return -1;
            }
            params[0] = to_string(days);
            return 1;
        }
        case 8:
            if (!read_value("ФИО: ", params[0]) || !read_value("Телефон: ", params[1])) {
                return -1;
            }
            return 2;
        case 9:
            if (!read_positive("Номер клиента: ", params[0]) ||
                !read_value("Новый телефон: ", params[1])) {
                return -1;
            }
            return 2;
        case 10:
            if (!read_positive("Номер клиента: ", params[0]) ||
                !read_positive("Номер занятия: ", params[1])) {
                return -1;
            }
            return 2;
        default:
            return 0;
    }
}

void print_result(PGresult* result) {
    int rows = PQntuples(result);
    int columns = PQnfields(result);
    if (rows == 0) {
        cout << "Строк нет.\n";
        return;
    }

    for (int column = 0; column < columns; ++column) {
        if (column > 0) {
            cout << " | ";
        }
        cout << PQfname(result, column);
    }
    cout << '\n';

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (column > 0) {
                cout << " | ";
            }
            cout << PQgetvalue(result, row, column);
        }
        cout << '\n';
    }
    cout << "Строк: " << rows << '\n';
}

void run_query(const Database& database, int choice) {
    string params[2];
    int count = read_params(choice, params);
    if (count == -1) {
        return;
    }

    const char* values[2];
    for (int i = 0; i < count; ++i) {
        values[i] = params[i].c_str();
    }

    PGresult* result = database.execute(get_query(choice), count, values);
    if (result == nullptr) {
        cerr << "Ошибка запроса: " << database.error();
        return;
    }

    if (PQresultStatus(result) == PGRES_TUPLES_OK) {
        print_result(result);
    } else {
        cerr << "Ошибка запроса: " << PQresultErrorMessage(result);
    }
    PQclear(result);
}

void run_menu(const Database& database) {
    while (true) {
        show_menu();
        string line;
        if (!getline(cin, line)) {
            break;
        }

        istringstream input(line);
        int choice;
        char extra;
        if (!(input >> choice) || (input >> extra) || choice < 0 || choice > query_count()) {
            cout << "Выбери пункт от 0 до " << query_count() << ".\n";
            continue;
        }
        if (choice == 0) {
            break;
        }
        run_query(database, choice);
    }
}
