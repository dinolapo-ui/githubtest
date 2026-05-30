#include "CommandProcessor.hpp"
#include <iostream>
#include <ctime>
#include <sstream>
#include <algorithm>

CommandProcessor::CommandProcessor() {}

CommandProcessor::~CommandProcessor() {}

void CommandProcessor::registerCommand(const std::string& command, CommandHandler handler) {
    commands_[command] = handler;
    std::cout << "[Processor] Registered command: " << command << "\n";
}

std::string CommandProcessor::process(const std::string& input) {
    std::string lang = detectLanguage(input);
    
    std::string lowerInput = input;
    std::transform(lowerInput.begin(), lowerInput.end(), lowerInput.begin(), ::tolower);
    
    size_t start = lowerInput.find_first_not_of(" ");
    if (start == std::string::npos) {
        return (lang == "ms") ? "Maaf, saya tidak mendengar apa-apa." : "I didn't catch that.";
    }
    
    size_t end = lowerInput.find_last_not_of(" ");
    lowerInput = lowerInput.substr(start, end - start + 1);
    
    for (const auto& [cmd, handler] : commands_) {
        if (lowerInput.find(cmd) != std::string::npos) {
            // FIX: Pass 'lowerInput' instead of 'args' so the handler 
            // can still see the keyword "pukul" or "masa"
            return handler(lowerInput); 
        }
    }
    
    if (lang == "ms") return "Maaf, saya tidak faham.";
    return "I'm sorry, I don't understand.";
}

void CommandProcessor::registerDefaultCommands() {
    registerCommand("hello", [this](const std::string& args) { return handleGreeting(args); });
    registerCommand("hi", [this](const std::string& args) { return handleGreeting(args); });
    registerCommand("apa khabar", [this](const std::string& args) { return handleGreeting(args); });
    registerCommand("selamat", [this](const std::string& args) { return handleGreeting(args); });
    
    registerCommand("time", [this](const std::string& args) { return handleTime(args); });
    registerCommand("masa", [this](const std::string& args) { return handleTime(args); });
    registerCommand("jam", [this](const std::string& args) { return handleTime(args); });
    registerCommand("pukul", [this](const std::string& args) { return handleTime(args); });
    
    registerCommand("system", [this](const std::string& args) { return handleSystemInfo(args); });
    registerCommand("info", [this](const std::string& args) { return handleSystemInfo(args); });
    registerCommand("status", [this](const std::string& args) { return handleSystemInfo(args); });
    
    registerCommand("exit", [this](const std::string& args) { return handleExit(args); });
    registerCommand("quit", [this](const std::string& args) { return handleExit(args); });
    registerCommand("keluar", [this](const std::string& args) { return handleExit(args); });
    registerCommand("tutup", [this](const std::string& args) { return handleExit(args); });
}

std::string CommandProcessor::detectLanguage(const std::string& text) {
    std::string lower = text;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    
    if (lower.find("apa") != std::string::npos || 
        lower.find("khabar") != std::string::npos || 
        lower.find("masa") != std::string::npos || 
        lower.find("pukul") != std::string::npos || 
        lower.find("selamat") != std::string::npos ||
        lower.find("tutup") != std::string::npos) { // Only ONE { here
        return "ms";
    }
    return "en";
}

std::string CommandProcessor::handleGreeting(const std::string& args) {
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);
    int hour = localTime->tm_hour;
    
    std::string timeGreeting;
    if (hour < 12) timeGreeting = "Good morning";
    else if (hour < 18) timeGreeting = "Good afternoon";
    else timeGreeting = "Good evening";
    
    if (args.find("khabar") != std::string::npos || 
        args.find("apa") != std::string::npos ||
        args.find("selamat") != std::string::npos) {
        return "Selamat datang! Saya SAGA, sedia untuk membantu.";
    }
    
    return timeGreeting + ", sir. SAGA is online and ready.";
}

std::string CommandProcessor::handleTime(const std::string& args) {
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);
    
    char buffer[100];
    
    if (args.find("masa") != std::string::npos || 
        args.find("jam") != std::string::npos ||
        args.find("pukul") != std::string::npos) {
        std::strftime(buffer, sizeof(buffer), "%H:%M", localTime);
        return "Masa sekarang ialah " + std::string(buffer) + ".";
    }
    
    std::strftime(buffer, sizeof(buffer), "%I:%M %p", localTime);
    return "The current time is " + std::string(buffer) + ".";
}

std::string CommandProcessor::handleSystemInfo(const std::string& args) {
    return "SAGA Core v1.0. All systems nominal. Standing by.";
}

std::string CommandProcessor::handleExit(const std::string& args) {
    if (args.find("keluar") != std::string::npos || args.find("tutup") != std::string::npos) {
        return "Saya tutup. Selamat tinggal.";
    }
    return "Shutting down. Goodbye, sir.";
}