#include "MemoryManager.hpp"
#include <iostream>

MemoryManager::MemoryManager() : db(nullptr) {}

bool MemoryManager::initialize() {
    if (sqlite3_open("data/saga_memory.db", &db) != SQLITE_OK) {
        return false;
    }
    
    // Create tables if they don't exist
    const char* sql = "CREATE TABLE IF NOT EXISTS interactions ("
                      "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,"
                      "user_input TEXT,"
                      "saga_response TEXT);";
                      
    char* errMsg = 0;
    sqlite3_exec(db, sql, 0, 0, &errMsg);
    return true;
}

bool MemoryManager::saveInteraction(const std::string& input, const std::string& response) {
    std::string sql = "INSERT INTO interactions (user_input, saga_response) VALUES ('" + input + "', '" + response + "');";
    return sqlite3_exec(db, sql.c_str(), 0, 0, 0) == SQLITE_OK;
}

MemoryManager::~MemoryManager() {
    if (db) sqlite3_close(db);
}