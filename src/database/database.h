#ifndef LR6_DATABASE_H
#define LR6_DATABASE_H

#include <libpq-fe.h>

class Database {
    PGconn* connection;

public:
    Database(bool ask_in_terminal = true, const char* password = nullptr);
    bool needs_password() const;
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    bool connected() const;
    const char* name() const;
    const char* error() const;
    PGresult* execute(const char* sql, int count, const char* values[]) const;
};

#endif
