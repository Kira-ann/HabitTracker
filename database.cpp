#include "database.h"
// Пользователи
pqxx::result Database::select_users(pqxx::connection& conn) {
    pqxx::work w(conn);
    pqxx::result result = w.exec("SELECT * FROM habit_tracker.users;");
    w.commit();
    return result;
}

pqxx::result Database::select_person(pqxx::connection& conn, const std::string& username) {
    pqxx::work w(conn);
    pqxx::result result = w.exec_params("SELECT id, username FROM habit_tracker.users WHERE username = $1;", username);
    w.commit();
    return result;
}

void Database::delete_user_by_username(pqxx::connection& conn, const std::string& username) {
    pqxx::work w(conn);
    w.exec_params("DELETE FROM habit_tracker.users WHERE username = $1;", username);
    w.commit();
}

void Database::insert_user(pqxx::connection& conn, const std::string& username) {
    pqxx::work w(conn);
    w.exec_params("INSERT INTO habit_tracker.users (username) VALUES($1);", username);
    w.commit();
}
// Привычки
int Database::insert_habit(pqxx::connection& conn, int user_id, const std::string& name, const std::string& start_date) {
    pqxx::work w(conn);
    pqxx::result r = w.exec_params("INSERT INTO habit_tracker.habits (user_id, name, start_date) VALUES($1, $2, $3) RETURNING id;", user_id, name, start_date);
    w.commit();
    return r[0]["id"].as<int>();
}

pqxx::result Database::select_habit(pqxx::connection& conn, int habit_id) {
    pqxx::work w(conn);
    pqxx::result result = w.exec_params("SELECT * FROM habit_tracker.habits WHERE id = $1;", habit_id);
    w.commit();
    return result;
}

pqxx::result Database::select_habits_by_user(pqxx::connection& conn, int user_id) {
    pqxx::work w(conn);
    pqxx::result result = w.exec_params("SELECT * FROM habit_tracker.habits WHERE user_id = $1;", user_id);
    w.commit();
    return result;
}

void Database::delete_habit(pqxx::connection& conn, int habit_id) {
    pqxx::work w(conn);
    w.exec_params("DELETE FROM habit_tracker.habits WHERE id = $1;", habit_id);
    w.commit();
}
// Отметки привычек
void Database::insert_habit_entry(pqxx::connection& conn, int habit_id, const std::string& entry_date, bool done) {
    pqxx::work w(conn);
    w.exec_params("INSERT INTO habit_tracker.habit_entries (habit_id, entry_date, done) VALUES($1, $2, $3);", habit_id, entry_date, done);
    w.commit();
}

pqxx::result Database::select_entries_by_habit(pqxx::connection& conn, int habit_id) {
    pqxx::work w(conn);
    pqxx::result result = w.exec_params("SELECT * FROM habit_tracker.habit_entries WHERE habit_id = $1;", habit_id);
    w.commit();
    return result;
}

pqxx::result Database::select_entry(pqxx::connection& conn, int habit_id, const std::string& entry_date) {
    pqxx::work w(conn);
    pqxx::result result = w.exec_params("SELECT * FROM habit_tracker.habit_entries WHERE habit_id = $1 AND entry_date = $2;", habit_id, entry_date);
    w.commit();
    return result;
}

void Database::update_entry(pqxx::connection& conn, int habit_id, const std::string& entry_date) {
    pqxx::work w(conn);
    w.exec_params("UPDATE habit_tracker.habit_entries SET done = NOT done WHERE habit_id = $1 AND entry_date = $2;", habit_id, entry_date);
    w.commit();
}