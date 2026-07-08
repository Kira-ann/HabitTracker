#include "json_utils.h"

nlohmann::json users_to_json(pqxx::result& result) {
    nlohmann::json users = nlohmann::json::array();
    for (const auto& row : result) {
        nlohmann::json user;
        user["id"] = row["id"].as<int>();
        user["username"] = row["username"].as<std::string>();
        users.push_back(user);
    }
    return users;
}

nlohmann::json user_to_json(pqxx::result& result) {
    nlohmann::json user;
    if (!result.empty()) {
        auto row = result[0];
        user["id"] = row["id"].as<int>();
        user["username"] = row["username"].as<std::string>();
    }
    return user;
}

nlohmann::json habits_to_json(pqxx::result& result) {
    nlohmann::json habits = nlohmann::json::array();
    for (const auto& row : result) {
        nlohmann::json habit;
        habit["id"] = row["id"].as<int>();
        habit["user_id"] = row["user_id"].as<int>();
        habit["habit_name"] = row["name"].as<std::string>();
        habit["start_date"] = row["start_date"].as<std::string>();
        habits.push_back(habit);
    }
    return habits;
}

nlohmann::json habit_to_json(pqxx::result& result) {
    nlohmann::json habit;
    if (!result.empty()) {
        auto row = result[0];
        habit["id"] = row["id"].as<int>();
        habit["user_id"] = row["user_id"].as<int>();
        habit["habit_name"] = row["name"].as<std::string>();
        habit["start_date"] = row["start_date"].as<std::string>();
    }
    return habit;
}

nlohmann::json entries_to_json(pqxx::result& result) {
    nlohmann::json entries = nlohmann::json::array();
    for (const auto& row : result) {
        nlohmann::json entry;
        entry["id"] = row["id"].as<int>();
        entry["habit_id"] = row["habit_id"].as<int>();
        entry["entry_date"] = row["entry_date"].as<std::string>();
        entry["done"] = row["done"].as<bool>();
        entries.push_back(entry);
    }
    return entries;
}

nlohmann::json entry_to_json(pqxx::result& result) {
    nlohmann::json entry;
    if (!result.empty()) {
        auto row = result[0];
        entry["id"] = row["id"].as<int>();
        entry["habit_id"] = row["habit_id"].as<int>();
        entry["entry_date"] = row["entry_date"].as<std::string>();
        entry["done"] = row["done"].as<bool>();
    }
    return entry;
}