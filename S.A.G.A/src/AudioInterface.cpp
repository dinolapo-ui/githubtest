#include"AudioInterface.hpp"
#include<iostream>
#include<thread>
#include<chrono>

AudioInterface::AudioInterface() : listening_(false) {}

AudioInterface::~AudioInterface() {
    stopListening();
}

bool AudioInterface::initialize()
{
    std::cout<<"[Audio] Interface initialized (simulated)\n";
    return true;
}
    void AudioInterface::startListening(WakeWordCallback callback)
    {
    listening_=true;
    std::cout<<"[Audio] Started  wake word detection...\n";
    //in real implementantion, this would use protaodio + wake word engine
    //for now, simulated in a separate thread
    std ::thread detectionThread(&AudioInterface::simulateWakeWordDetection,this,callback);
    detectionThread.detach();
    }
    void AudioInterface::stopListening()
    {
    listening_=false;
    std::cout<<"[Audio] Stoppend listening\n";
    }
    
    
    std::vector<float> AudioInterface::recordAudio(int seconds)
{
    std::cout<<"[Audio] Recording "<<seconds<<"seconds of audio...\n";
    //Simulate return empty vector
    //Real implementation would use PortAudio to capture miccophone data
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    return std::vector<float>();
}

void AudioInterface::simulateWakeWordDetection(WakeWordCallback callback)
{
    std::this_thread::sleep_for(std::chrono::seconds(2));
    callback();
}
void AudioInterface::setWakeWord(const std::string& wakeWord) {
    wakeWord_ = wakeWord;
    std::cout << "[Audio] Wake word set to: " << wakeWord << "\n";
}



       