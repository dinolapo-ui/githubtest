 #include "SagaCore.hpp"  // Changed from JarvisCore.hpp
#include <iostream>
#include <exception>

int main() {
    try {
        // Create SAGA with custom name and wake word
        SagaCore saga("SAGA", "saga");  // Changed from JarvisCore/J.A.R.V.I.S.
        
        // Initialize all systems
        saga.initialize();
        
        // Optional: set language (default is English)
        // saga.setLanguage("ms");  // Uncomment for Malay default
        
        // Start main interaction loop
        saga.run();
        
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }
    
    std::cout << "Program ended.\n";
    return 0;
}