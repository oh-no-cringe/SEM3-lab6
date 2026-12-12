#include "app/menu.h"
#include "database/database.h"

#include <iostream>

int main() {
    Database database;
    if (!database.connected()) {
        std::cerr << "Ошибка подключения. " << database.error();
        return 1;
    }

    std::cout << "Подключились к базе: " << database.name() << '\n';
    run_menu(database);
}
