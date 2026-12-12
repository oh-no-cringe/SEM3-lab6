#include "database.h"

#include <cstdlib>
#include <readpassphrase.h>

using namespace std;

const char* setting(const char* name, const char* fallback) {
    const char* value = getenv(name);
    if (value == nullptr || *value == '\0') {
        return fallback;
    }
    return value;
}

PGconn* open_connection(const char* password = nullptr) {
    const char* keys[] = {"host", "port", "dbname", "user", "password", nullptr};
    const char* values[] = {
        setting("PGHOST", "127.0.0.1"),
        setting("PGPORT", "5432"),
        setting("PGDATABASE", "fitness_club"),
        setting("PGUSER", "postgres"),
        password,
        nullptr
    };
    return PQconnectdbParams(keys, values, 0);
}

Database::Database(bool ask_in_terminal, const char* given_password) {
    connection = open_connection(given_password);
    if (ask_in_terminal && needs_password()) {
        char password[1024] = {};
        if (readpassphrase("Пароль PostgreSQL: ", password, sizeof(password),
                           RPP_REQUIRE_TTY) != nullptr && password[0] != '\0') {
            PQfinish(connection);
            connection = open_connection(password);
        }
    }
}

Database::~Database() {
    PQfinish(connection);
}

bool Database::needs_password() const {
    return connection != nullptr && PQconnectionNeedsPassword(connection);
}

bool Database::connected() const {
    return connection != nullptr && PQstatus(connection) == CONNECTION_OK;
}

const char* Database::name() const {
    return PQdb(connection);
}

const char* Database::error() const {
    if (connection == nullptr) {
        return "Не удалось создать соединение.\n";
    }
    return PQerrorMessage(connection);
}

PGresult* Database::execute(const char* sql, int count, const char* values[]) const {
    return PQexecParams(connection, sql, count, nullptr, values, nullptr, nullptr, 0);
}
