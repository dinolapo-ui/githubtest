#include "ScheduleManager.hpp"

ScheduleManager::ScheduleManager(sqlite3* existingDb) : db(existingDb) {
    const char* sql = "CREATE TABLE IF NOT EXISTS schedule ("
                      "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "title TEXT,"
                      "event_date DATE,"
                      "event_time TIME);";
    sqlite3_exec(db, sql, 0, 0, 0);
}

bool ScheduleManager::addEvent(const std::string& title, const std::string& date, const std::string& time) {
    std::string sql = "INSERT INTO schedule (title, event_date, event_time) VALUES ('" 
                      + title + "', '" + date + "', '" + time + "');";
    return sqlite3_exec(db, sql.c_str(), 0, 0, 0) == SQLITE_OK;
}