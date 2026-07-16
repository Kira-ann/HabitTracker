#define CPPHTTPLIB_USE_STD_REGEX 0
#include <httplib.h>
#include <pqxx/pqxx>
#include "database.h"
#include "connection_pool.h"
#include <nlohmann/json.hpp>
#include "json_utils.h"



void setup_routes(httplib::Server& svr,  ConnectionPool& pool){
    // Пользователи
    svr.Get("/users", [&pool](const httplib::Request& req, httplib::Response& res) {
            auto conn = pool.acquire();
            pqxx::result result = Database::select_users(*conn);
            nlohmann::json users = users_to_json(result);
            res.set_content(users.dump(), "application/json");
        });

    svr.Get(R"(/users/([a-zA-Zа-яА-ЯёЁ0-9_]+))", [&pool](const httplib::Request& req, httplib::Response& res) {
        auto conn = pool.acquire();
        try {
            std::string username = req.matches[1];
            pqxx::result result = Database::select_person(*conn, username);
            
            if (result.empty()) {
                res.status = 404;
                res.set_content("{\"error\":\"User not found\"}", "application/json");
                return;
            }
            
            nlohmann::json user = user_to_json(result);
            res.set_content(user.dump(), "application/json");
        }
        catch (const std::exception& e) {
            res.status = 500;
            res.set_content("{\"error\":\"Internal server error\"}", "application/json");
        }
    });

    svr.Post("/users", [&pool](const httplib::Request& req, httplib::Response& res) {
        auto conn = pool.acquire();
        try {
            auto body = nlohmann::json::parse(req.body);
            std::string username = body["username"];
            if (username.empty()) {
                res.status = 400;
                res.set_content("{\"error\":\"Username cannot be empty\"}", "application/json");
                return;
            }
            Database::insert_user(*conn, username);
            pqxx::result result = Database::select_person(*conn, username);
            nlohmann::json user = user_to_json(result);
            res.status = 201;
            res.set_content(user.dump(), "application/json");
        }
        catch (...) {
            res.status = 400;
            res.set_content("{\"error\":\"Invalid request\"}", "application/json");
        }
    });

    svr.Delete(R"(/users/([a-zA-Zа-яА-ЯёЁ0-9_]+))", [&pool](const httplib::Request& req, httplib::Response& res) {
        auto conn = pool.acquire();
        try {
            std::string username = req.matches[1];
            pqxx::result check = Database::select_person(*conn, username);
            if (check.empty()) {
                res.status = 404;
                res.set_content("{\"error\":\"User not found\"}", "application/json");
                return;
            }
            Database::delete_user_by_username(*conn, username);
            
            res.status = 200;
            res.set_content("{\"message\":\"User deleted successfully\"}", "application/json");
        }
        catch (const std::exception& e) {
            res.status = 500;
            res.set_content("{\"error\":\"Internal server error\"}", "application/json");
        }
    });
    // Привычки
    svr.Get(R"(/users/(\d+)/habits)", [&pool](const httplib::Request& req, httplib::Response& res) {
        auto conn = pool.acquire();
        int user_id = std::stoi(req.matches[1]);
        pqxx::result result = Database::select_habits_by_user(*conn, user_id);
        nlohmann::json users = habits_to_json(result);
        res.set_content(users.dump(), "application/json");
    });

    svr.Post("/habits", [&pool](const httplib::Request& req, httplib::Response& res) {
        auto conn = pool.acquire();
        try {
            auto body = nlohmann::json::parse(req.body);
            std::string name = body["name"];
            int user_id = body["user_id"];
            std::string start_date = body["start_date"];
            if (name.empty()) {
                res.status = 400;
                res.set_content("{\"error\":\"Username cannot be empty\"}", "application/json");
                return;
            }
            int id_habit = Database::insert_habit(*conn, user_id, name, start_date);
            pqxx::result result = Database::select_habit(*conn, id_habit);
            nlohmann::json habit = habit_to_json(result);
            res.status = 201;
            res.set_content(habit.dump(), "application/json");
        }
        catch (...) {
            res.status = 400;
            res.set_content("{\"error\":\"Invalid request\"}", "application/json");
        }
    });

    svr.Delete(R"(/habits/(\d+))", [&pool](const httplib::Request& req, httplib::Response& res) {
        auto conn = pool.acquire();
        try {
            int habit_id = std::stoi(req.matches[1]);
            pqxx::result check = Database::select_habit(*conn, habit_id);
            if (check.empty()) {
                res.status = 404;
                res.set_content("{\"error\":\"Habit not found\"}", "application/json");
                return;
            }
            Database::delete_habit(*conn, habit_id);

            res.status = 200;
            res.set_content("{\"message\":\"Habit deleted successfully\"}", "application/json");
        }
        catch (const std::exception& e) {
            res.status = 500;
            res.set_content("{\"error\":\"Internal server error\"}", "application/json");
        }
    });
// ОТметки привычек
    svr.Get(R"(/habits/(\d+)/entries)", [&pool](const httplib::Request& req, httplib::Response& res) {
        auto conn = pool.acquire();
        int habit_id = std::stoi(req.matches[1]);
        pqxx::result result = Database::select_entries_by_habit(*conn, habit_id);
        nlohmann::json entry = entries_to_json(result);
        res.set_content(entry.dump(), "application/json");
    });
    svr.Post(R"(/habits/(\d+)/entries)", [&pool](const httplib::Request& req, httplib::Response& res) {
        auto conn = pool.acquire();
        try {
            int habit_id = std::stoi(req.matches[1]);
            auto body = nlohmann::json::parse(req.body);
            std::string entry_date = body["entry_date"];
            auto result = Database::select_entry(*conn, habit_id, entry_date);
            if (result.empty()){
                Database::insert_habit_entry(*conn, habit_id, entry_date, true);
            } else {
                Database::update_entry(*conn, habit_id, entry_date);
            }
            auto updated_result = Database::select_entry(*conn, habit_id, entry_date);
            nlohmann::json entry = entry_to_json(updated_result);
            res.status = 201;
            res.set_content(entry.dump(), "application/json");
        }
        catch (...) {
            res.status = 400;
            res.set_content("{\"error\":\"Invalid request\"}", "application/json");
        }
    });

}