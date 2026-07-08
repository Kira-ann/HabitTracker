#pragma once
#include <pqxx/pqxx>
#include <nlohmann/json.hpp>

nlohmann::json users_to_json(pqxx::result& result);
nlohmann::json user_to_json(pqxx::result& result);
nlohmann::json habits_to_json(pqxx::result& result);
nlohmann::json habit_to_json(pqxx::result& result);
nlohmann::json entries_to_json(pqxx::result& result);
nlohmann::json entry_to_json(pqxx::result& result);