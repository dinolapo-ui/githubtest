#pragma once
#include<string>
#include<memory>
#include<atomic>
#include "CommandProcessor.hpp"
#include "MemoryManager.hpp"
#include "ScheduleManager.hpp"
//Forward declaration
class AudioInterface;
class SpeechEngine;
class CommandProcessor;

class SagaCore
{
    public:
    SagaCore(const std::string& name, const std::string& wakeWord);
    ~SagaCore();

    //Delete copy constructor and assignment 
    SagaCore(const SagaCore&)=delete;
    SagaCore& operator=(const SagaCore&)=delete;

    //main lifecycle
    void initialize();
    void run();
    void shutdown();

    // Configuration
    void setLanguage(const std ::string& lang);//"en" or "ms"
    bool isRunning() const;

    private:
    std::string assistantName_;
    std::string wakeWord_;
    std::string currentLanguage_;
    std::atomic<bool>running_;

    std::unique_ptr<AudioInterface>audio_;
    std::unique_ptr<SpeechEngine>speech_; 
    std::unique_ptr<CommandProcessor>processor_;

    CommandProcessor processor; 
    MemoryManager memoryManager;
    ScheduleManager scheduleManager;

    void mainLoop();
    void handleCommand(const std::string&command);
};
