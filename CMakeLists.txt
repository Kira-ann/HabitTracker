cmake_minimum_required(VERSION 3.16)
project(HabitTracker)

set(CMAKE_CXX_STANDARD 20)

find_package(libpqxx CONFIG REQUIRED)
find_package(httplib CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
add_executable(habit_app main.cpp database.cpp connection_pool.cpp json_utils.cpp routers.cpp)
target_link_libraries(habit_app PRIVATE libpqxx::pqxx httplib::httplib nlohmann_json::nlohmann_json)
