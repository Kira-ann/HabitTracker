#include "connection_pool.h"

ConnectionPool::ConnectionPool(const std::string& conn_str, size_t size) : conn_str_(conn_str) {
    for (size_t i = 0; i < size; ++i) {
        pool_.push(std::make_unique<pqxx::connection>(conn_str_));
    }
}

auto ConnectionPool::acquire() -> std::unique_ptr<pqxx::connection, std::function<void(pqxx::connection*)>> {
    std::unique_lock<std::mutex> lock(mtx_); // здесь unique_lock нужен для cv_.wait, его нельзя заменить на ручной
    while (pool_.empty()) {
        cv_.wait(lock);
    }
    
    auto conn = std::move(pool_.front());
    pool_.pop();
    lock.unlock();

    if (!conn->is_open()) {
        conn = std::make_unique<pqxx::connection>(conn_str_);
    }
    auto deleter = [this](pqxx::connection* c) {
        release(std::unique_ptr<pqxx::connection>(c));
    };
    
    return {conn.release(), deleter};
}

void ConnectionPool::release(std::unique_ptr<pqxx::connection> conn) {
    {
        std::lock_guard<std::mutex> lock(mtx_);
        pool_.push(std::move(conn));
    }
    
    cv_.notify_one();
}