#pragma once
#include <string>

class SpeechEngine {
public:
    SpeechEngine();
    ~SpeechEngine();
    
    void initialize();
    void speak(const std::string& text, const std::string& language = "en");
    std::string listenAndTranscribe();
    void setVoice(const std::string& language);

private:
    std::string currentVoice_;
    
    // ADD THESE - they were missing!
    void speakWindowsSAPI(const std::string& text);
    void speakMalay(const std::string& text);
};