CXX ?= c++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic
PG_CONFIG ?= /Library/PostgreSQL/19/bin/pg_config
PG_INCLUDE = $(shell "$(PG_CONFIG)" --includedir)
PG_LIB = $(shell "$(PG_CONFIG)" --libdir)

TARGET = build/fitness_club
SOURCES = src/main.cpp src/app/menu.cpp src/database/database.cpp src/fitness/queries.cpp
HEADERS = src/app/menu.h src/database/database.h src/fitness/queries.h

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS) Makefile
	mkdir -p build
	$(CXX) $(CXXFLAGS) -Isrc -I"$(PG_INCLUDE)" $(SOURCES) -L"$(PG_LIB)" -Wl,-rpath,"$(PG_LIB)" -lpq -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

QT_PREFIX ?= /opt/homebrew

.PHONY: qt run-qt

qt:
	cmake -S . -B build/qt -DCMAKE_PREFIX_PATH="$(QT_PREFIX)" -DPOSTGRESQL_ROOT="$(dir $(PG_CONFIG)).."
	cmake --build build/qt

run-qt: qt
	./build/qt/fitness_qt.app/Contents/MacOS/fitness_qt
