#ifndef SCHEDULE_MANAGER_HPP
#define SCHEDULE_MANAGER_HPP

#include <string>
#include <vector>
extern "C" {
#include "sqlite3.h"
}

struct Event {
    std::string title;
    std::string date; // Format: YYYY-MM-DD
    std::string time;
};

class ScheduleManager {
private:
    sqlite3* db;
public:
    ScheduleManager(sqlite3* existingDb); // Share the same DB connection
    
    bool addEvent(const std::string& title, const std::string& date, const std::string& time);
    std::vector<Event> getEventsForToday();
    void checkReminders();
};

#endif