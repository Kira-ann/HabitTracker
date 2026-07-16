cmake_minimum_required(VERSION 3.16)
project(HabitTracker)

set(CMAKE_CXX_STANDARD 20)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED libpqxx)

find_package(nlohmann_json CONFIG REQUIRED)

find_library(HTTPLIB_LIBRARY NAMES cpp-httplib httplib REQUIRED)
find_path(HTTPLIB_INCLUDE_DIR NAMES httplib.h PATHS /usr/include/cpp-httplib REQUIRED)

add_executable(habit_app
    main.cpp
    database.cpp
    connection_pool.cpp
    json_utils.cpp
    routers.cpp
)

target_link_libraries(habit_app PRIVATE
    ${PQXX_LIBRARIES}
    ${HTTPLIB_LIBRARY}
    nlohmann_json::nlohmann_json
)

target_include_directories(habit_app PRIVATE
    ${PQXX_INCLUDE_DIRS}
    ${HTTPLIB_INCLUDE_DIR}
)