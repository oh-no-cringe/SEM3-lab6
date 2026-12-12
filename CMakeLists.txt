cmake_minimum_required(VERSION 3.21)
project(FitnessClub LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
set(POSTGRESQL_ROOT "/Library/PostgreSQL/19" CACHE PATH "PostgreSQL installation")
find_path(PG_INCLUDE libpq-fe.h HINTS "${POSTGRESQL_ROOT}/include" REQUIRED)
find_library(PG_LIBRARY pq HINTS "${POSTGRESQL_ROOT}/lib" REQUIRED)

add_executable(fitness_qt MACOSX_BUNDLE
    src/qt/main.cpp
    src/qt/window.cpp
    src/database/database.cpp
    src/fitness/queries.cpp
)
target_compile_features(fitness_qt PRIVATE cxx_std_17)
target_include_directories(fitness_qt PRIVATE src "${PG_INCLUDE}")
target_link_libraries(fitness_qt PRIVATE Qt6::Widgets "${PG_LIBRARY}")
set_target_properties(fitness_qt PROPERTIES MACOSX_BUNDLE_BUNDLE_NAME "Фитнес-клуб")
