#include <iostream>
#include <csignal>
#include <atomic>
#include <chrono>
#include <thread>
#include "post_manager.h"
#include "health_monitor.h"
#include "communication_manager.h"

enum class SystemMode
{
    INIT,
    APPLICATION,
    DATALOAD,
    FAIL
};

static volatile std::sig_atomic_t running = 1;

void signalHandler(int)
{
    running = 0;
}

const char* modeToString(SystemMode mode)
{
    switch (mode)
    {
        case SystemMode::INIT:
            return "INIT";

        case SystemMode::APPLICATION:
            return "APPLICATION";

        case SystemMode::DATALOAD:
            return "DATALOAD";

        case SystemMode::FAIL:
            return "FAIL";
    }

    return "UNKNOWN";
}

bool performInitialization()
{
    std::cout << "[SYSTEM] Initializing platform..."
              << std::endl;

    PostManager postManager;
    CommunicationManager communicationManager;

    communicationManager.initialize();
    communicationManager.monitor();
    
    return postManager.runAllTests();
}

int main()
{
    std::signal(SIGTERM, signalHandler);
    std::signal(SIGINT, signalHandler);

    SystemMode currentMode = SystemMode::INIT;

    std::cout << "[SYSTEM] System Manager started"
              << std::endl;

    std::cout << "[SYSTEM] Mode: "
              << modeToString(currentMode)
              << std::endl;

    if (performInitialization())
    {
        currentMode = SystemMode::APPLICATION;
    }
    else
    {
        currentMode = SystemMode::FAIL;
    }

    communicationManager.monitor();
    
    if (currentMode == SystemMode::APPLICATION)
    {
        communicationManager.initialize();
    }
    
    std::cout << "[SYSTEM] Mode: "
              << modeToString(currentMode)
              << std::endl;
    
    HealthMonitor healthMonitor;
    
    while (running)
    {
        if (currentMode == SystemMode::APPLICATION)
        {
            healthMonitor.checkSystemHealth();
            
            communicationManager.checkCommunicationStatus();
        }
        
        for (int i = 0; i < 5 && running; ++i)
        {
            std::this_thread::sleep_for(
                std::chrono::seconds(1)
            );
        }
    }
    
    std::cout << "[SYSTEM] System Manager stopped"
              << std::endl;

    return 0;
}
