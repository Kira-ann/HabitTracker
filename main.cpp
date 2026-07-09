#define CPPHTTPLIB_USE_STD_REGEX 0
#include <iostream>
#include <httplib.h>
#include <string>
#include <nlohmann/json.hpp>
#include "connection_pool.h"
#include "routers.h"

std::string get_db_connection_string() {
    return "dbname=" + std::string(std::getenv("DB_NAME")) +
        " user=" + std::string(std::getenv("DB_USER")) +
        " password=" + std::string(std::getenv("DB_PASSWORD")) +
        " host=" + std::string(std::getenv("DB_HOST")) +
        " port=" + std::string(std::getenv("DB_PORT"))  +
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