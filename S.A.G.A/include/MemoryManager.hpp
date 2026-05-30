#ifndef MEMORY_MANAGER_HPP
#define MEMORY_MANAGER_HPP

#include<string>
#include<vector>

extern "C" {
#include "sqlite3.h"
}

struct MemoryEntery {
    int id;
    std::string timestamp;
    std::string user_input;
    std::string saga_response;
};

class MemoryManager {
    private:
    sqlite3* db;
    public:
    MemoryManager();
    ~MemoryManager();

    bool initialize();
    bool saveInteraction( const std ::string& input, const std::string& response);
    std::vector<MemoryEntery> getRecentContaxt(int limit = 5);
};

#endif // MEMORY_MANAGER_HPP