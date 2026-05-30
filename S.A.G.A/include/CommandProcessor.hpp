#pragma once
#include<string>
#include<map>
#include<functional>

class CommandProcessor
{
    public:
    using CommandHandler=std::function<std::string(const std::string&)>;

    CommandProcessor();
    ~CommandProcessor();

    void registerCommand(const std::string& command, CommandHandler handler);
    std ::string process(const std::string& input);

    //Built-in commands
    void registerDefaultCommands();

    private:
    std::map<std::string, CommandHandler>commands_;

    //language detection
    std::string detectLanguage(const std::string& text);

    //Built-in handlers
    std:: string handleGreeting(const std::string& args);
    std::string handleTime(const std::string& args);
    std::string handleSystemInfo(const std::string& args);
    std::string handleExit(const std::string& args);
};