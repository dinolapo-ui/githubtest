#include "SagaCore.hpp"
#include "AudioInterface.hpp"
#include "SpeechEngine.hpp"
#include "CommandProcessor.hpp"
#include "MemoryManager.hpp"
#include "ScheduleManager.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>

SagaCore::SagaCore(const std::string& name, const std::string& wakeWord)
    : assistantName_(name)
    , wakeWord_(wakeWord)
    , currentLanguage_("en")
    , running_(false)
    , memoryManager()
    , scheduleManager(nullptr)
{
    std::cout << "[" << assistantName_ << "] Core constructor called\n";

    // Fix 1: Single < instead of << in make_unique
    audio_    = std::make_unique<AudioInterface>();
    speech_   = std::make_unique<SpeechEngine>();
    processor_= std::make_unique<CommandProcessor>();

    // Initialize schedule manager (raw pointer)
    scheduleManager_ = new ScheduleManager();

    // Register default commands ONCE here only (removed duplicate in initialize())
    processor_->registerDefaultCommands();

    // Register Memory commands
    processor_->registerCommand("ingat", [this](const std::string& args) {
        memoryManager.saveInteraction(args, "Noted");
        return std::string("Noted: ") + args;
    });

    // Register Schedule commands
    processor_->registerCommand("jadual", [this](const std::string& args) {
        if (!scheduleManager) {
            return std::string("Error: Schedule manager not initialized");
        }
        bool success = scheduleManager->addEvent("New Event", "2026-05-16", "12:00");
        return success ? std::string("Success") : std::string("Failed");
    });

    // Set wake word
    if (audio_) {
        audio_->setWakeWord(wakeWord_);
    }

    std::cout << "[" << assistantName_ << "] All systems online. Wake word: \""
              << wakeWord_ << "\"\n";
}

SagaCore::~SagaCore()
{
    // Fix 3 & 4: shutdown() handles the message and cleanup,
    // destructor just cleans up the raw pointer after
    shutdown();

    if (scheduleManager_) {
        delete scheduleManager_;
        scheduleManager_ = nullptr;
    }

    // Message AFTER cleanup so it accurately reflects state
    std::cout << "[" << assistantName_ << "] Destroyed.\n";
}

void SagaCore::initialize()
{
    std::cout << "[" << assistantName_ << "] Initializing core systems...\n";

    if (!audio_) {
        std::cerr << "[" << assistantName_ << "] Audio interface not created\n";
        return;
    }

    if (!audio_->initialize()) {
        std::cerr << "[" << assistantName_ << "] Failed to initialize audio interface\n";
        return;
    }

    if (!speech_) {
        std::cerr << "[" << assistantName_ << "] Speech engine not created\n";
        return;
    }

    if (!speech_->initialize()) {
        std::cerr << "[" << assistantName_ << "] Failed to initialize speech engine\n";
        return;
    }

    if (!processor_) {
        std::cerr << "[" << assistantName_ << "] Command processor not created\n";
        return;
    }

    // Fix 2: Removed duplicate registerDefaultCommands() — already called in constructor
    audio_->setWakeWord(wakeWord_);

    running_ = true;
    std::cout << "[" << assistantName_ << "] Initialization complete\n";
}

void SagaCore::run()
{
    if (!running_) {
        std::cout << "[" << assistantName_ << "] Error: Not initialized. Call initialize() first.\n";
        return;
    }

    std::cout << "[" << assistantName_ << "] Starting main loop...\n";

    std::string input;

    while (running_.load()) {
        std::cout << "\n[" << assistantName_ << "] Listening... (type 'exit' to quit)\n> ";
        std::getline(std::cin, input);

        if (input.empty()) continue;

        if (input == "exit") {
            handleCommand("exit");
            break;
        }

        size_t pos = input.find(wakeWord_);
        if (pos != std::string::npos) {
            std::string command = input.substr(pos + wakeWord_.length());

            size_t start = command.find_first_not_of(" \t");
            if (start != std::string::npos) {
                command = command.substr(start);
            }

            if (!command.empty()) {
                handleCommand(command);
            } else {
                std::cout << "[" << assistantName_ << "] Yes? Please give a command.\n";
            }
        } else {
            std::cout << "[" << assistantName_ << "] Say \""
                      << wakeWord_ << "\" first to activate.\n";
        }
    }
}

void SagaCore::shutdown()
{
    if (running_) {
        running_ = false;

        if (audio_) {
            audio_->stopListening();
        }

        // Fix 4: Only one "Shutting down" message, here in shutdown()
        std::cout << "[" << assistantName_ << "] Shutting down...\n";
    }
}

void SagaCore::setLanguage(const std::string& lang)
{
    currentLanguage_ = lang;
    if (speech_) {
        speech_->setVoice(lang);
    }
    std::cout << "[" << assistantName_ << "] Language set to: " << lang << "\n";
}

bool SagaCore::isRunning() const
{
    return running_;
}

void SagaCore::handleCommand(const std::string& command)
{
    if (!processor_) {
        std::cerr << "[" << assistantName_ << "] Error: Command processor not available\n";
        return;
    }

    std::string response = processor_->process(command);

    if (speech_) {
        speech_->speak(response, currentLanguage_);
    }

    std::cout << "[" << assistantName_ << "] " << response << "\n";
}