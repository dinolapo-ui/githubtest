# pragma once
#include<string>
#include<vector>
#include<functional>

class AudioInterface
{
    public:
    using WakeWordCallback=std::function<void()>;

    AudioInterface();
    ~AudioInterface();

    bool initialize();
    void setWakeWord(const std::string& wakeWord);
    void startListening(WakeWordCallback callback);
    void stopListening();

    //Record audio to file(for speech recognition)
    std::vector<float> recordAudio(int seconds);
    bool isListening()const;

    private:
    std::string wakeWord_;
    bool listening_;

    //simulated for now, replace wint real audio library later
    void simulateWakeWordDetection(WakeWordCallback callback);

};
