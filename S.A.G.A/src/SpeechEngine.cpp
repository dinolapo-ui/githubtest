#include "SpeechEngine.hpp"
#include <iostream>
#include <windows.h>
#include <sapi.h>
#include <sphelper.h>  // For voice enumeration

#pragma comment(lib, "sapi.lib")

SpeechEngine::SpeechEngine() {}

SpeechEngine::~SpeechEngine() {}

void SpeechEngine::initialize() {
    std::cout << "[Speech] Engine initialized\n";
}

void SpeechEngine::speak(const std::string& text, const std::string& language) {
    std::cout << "[Speech] Speaking (" << language << "): \"" << text << "\"\n";
    
    if (language == "ms" || language == "malay") {
        speakMalay(text);
    } else {
        speakWindowsSAPI(text);
    }
}

std::string SpeechEngine::listenAndTranscribe() {
    std::cout << "[Speech] Listening for speech...\n";
    // Simulated - real implementation would call Whisper
    return "hello saga what time is it";
}

void SpeechEngine::setVoice(const std::string& language) {
    currentVoice_ = language;
    std::cout << "[Speech] Voice set for language: " << language << "\n";
}

void SpeechEngine::speakWindowsSAPI(const std::string& text) {
    ISpVoice* pVoice = nullptr;
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    
    if (SUCCEEDED(hr)) {
        hr = CoCreateInstance(CLSID_SpVoice, nullptr, CLSCTX_ALL, IID_ISpVoice, (void**)&pVoice);
        
        if (SUCCEEDED(hr) && pVoice) {
            int wlen = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, nullptr, 0);
            wchar_t* wtext = new wchar_t[wlen];
            MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, wtext, wlen);
            
            pVoice->Speak(wtext, SPF_DEFAULT, nullptr);
            
            delete[] wtext;
            pVoice->Release();
        }
        CoUninitialize();
    }
}

void SpeechEngine::speakMalay(const std::string& text) {
    ISpVoice* pVoice = nullptr;
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool malayVoiceFound = false;
    
    if (SUCCEEDED(hr)) {
        hr = CoCreateInstance(CLSID_SpVoice, nullptr, CLSCTX_ALL, IID_ISpVoice, (void**)&pVoice);
        
        if (SUCCEEDED(hr) && pVoice) {
            // Try to find Malay voice (Language ID 0x043E = ms-MY)
            IEnumSpObjectTokens* voiceEnum = nullptr;
            
            // Search for Malay voices
            if (SUCCEEDED(SpEnumTokens(SPCAT_VOICES, L"Language=43E", nullptr, &voiceEnum))) {
                ISpObjectToken* malayToken = nullptr;
                ULONG fetched = 0;
                
                if (SUCCEEDED(voiceEnum->Next(1, &malayToken, &fetched)) && fetched == 1) {
                    if (SUCCEEDED(pVoice->SetVoice(malayToken))) {
                        malayVoiceFound = true;
                        std::cout << "[Speech] Malay voice found and set\n";
                    }
                    malayToken->Release();
                }
                voiceEnum->Release();
            }
            
            // If no Malay voice, try to find any Asian voice or use default
            if (!malayVoiceFound) {
                std::cout << "[Speech] No Malay voice found, using default voice\n";
            }
            
            // Convert UTF-8 to wide string
            int wlen = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, nullptr, 0);
            wchar_t* wtext = new wchar_t[wlen];
            MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, wtext, wlen);
            
            pVoice->Speak(wtext, SPF_DEFAULT, nullptr);
            
            delete[] wtext;
            pVoice->Release();
        }
        CoUninitialize();
    }
}