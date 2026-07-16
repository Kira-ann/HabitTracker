#pragma once
#include <pqxx/pqxx>
#include <memory>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <string>
#include <functional>

class ConnectionPool {
public:
    ConnectionPool(const std::string& conn_str, size_t size);
    
    auto acquire() -> std::unique_ptr<pqxx::connection, std::function<void(pqxx::connection*)>>;

private:
    void release(std::unique_ptr<pqxx::connection> conn);
    
    std::queue<std::unique_ptr<pqxx::connection>> pool_;
    std::mutex mtx_;
    std::condition_variable cv_;
    std::string conn_str_;
};