#pragma once
#include <pqxx/pqxx>
#include <string>

class Database {
public:
    
    // Пользователи
    static pqxx::result select_users(pqxx::connection&);
    static pqxx::result select_person(pqxx::connection&, const std::string& username);
    static void insert_user(pqxx::connection&, const std::string& username);
    static void delete_user_by_username(pqxx::connection& conn, const std::string& username);
    
    // Привычки
    static int insert_habit(pqxx::connection&, int user_id, const std::string& name, const std::string& start_date);
    static pqxx::result select_habit(pqxx::connection&, int habit_id);
    static pqxx::result select_habits_by_user(pqxx::connection&, int user_id);
    static void delete_habit(pqxx::connection& conn, int habit_id);
    
    // Отметки
    static void insert_habit_entry(pqxx::connection&, int habit_id, const std::string& entry_date, bool done);
    static pqxx::result select_entries_by_habit(pqxx::connection&, int habit_id);
    static pqxx::result select_entry(pqxx::connection&, int habit_id, const std::string& entry_date);
    static void update_entry(pqxx::connection&, int habit_id, const std::string& entry_date);
};