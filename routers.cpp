#include <httplib.h>
#include <pqxx/pqxx>
#include "database.h"
#include "connection_pool.h"
#include <nlohmann/json.hpp>
#include "json_utils.h"



void setup_routes(httplib::Server& svr,  ConnectionPool& pool){
    svr.Get("/users", [&pool](const httplib::Request& req, httplib::Response& res) {
            auto conn = pool.acquire();
            pqxx::result result = Database::select_users(*conn);
            nlohmann::json users = users_to_json(result);
            res.set_content(users.dump(), "application/json");
        });

        svr.Post("/users", [&pool](const httplib::Request& req, httplib::Response& res) {
            auto conn = pool.acquire();
            try {
                auto body = nlohmann::json::parse(req.body);
                std::string username = body["username"];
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