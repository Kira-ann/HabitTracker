#define CPPHTTPLIB_USE_STD_REGEX 0
#include <iostream>
#include <httplib.h>
#include <string>
#include <nlohmann/json.hpp>
#include "connection_pool.h"
#include "routers.h"

std::string get_db_connection_string() {
    const char* db_name = std::getenv("DB_NAME");
    const char* db_user = std::getenv("DB_USER");
    const char* db_password = std::getenv("DB_PASSWORD");
    const char* db_host = std::getenv("DB_HOST");
    const char* db_port = std::getenv("DB_PORT");

    if (!db_name || !db_user || !db_password || !db_host || !db_port) {
        throw std::runtime_error("Missing required environment variables!");
    }

    return "dbname=" + std::string(db_name) +
        " user=" + std::string(db_user) +
        " password=" + std::string(db_password) +
        " host=" + std::string(db_host) +
        " port=" + std::string(db_port) +
        " client_encoding=UTF8";
}

int main(){
    try {
        std::string conn_string = get_db_connection_string();
        ConnectionPool pool(conn_string, 4);
        httplib::Server svr;
        setup_routes(svr, pool);

        svr.new_task_queue = [] { return new httplib::ThreadPool(4); };
        int port = std::stoi(std::getenv("SERVER_PORT"));
        std::string host = std::getenv("SERVER_HOST");
        svr.listen(host.c_str(), port);
    }   
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }  
    return 0;
}