#include <iostream>
#include <csignal>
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

bool performInitialization(CommunicationManager& communicationManager)
{
    std::cout << "[SYSTEM] Initializing platform..."
              << std::endl;

    PostManager postManager;

    // Initialize Communication Manager once.
    if (!communicationManager.initialize())
    {
        std::cout << "[COMM] Initialization failed"
                  << std::endl;

        return false;
    }

    // Report initial Ethernet status.
    communicationManager.monitor();

    // Execute existing POST checks.
    return postManager.runAllTests();
}

int main()
{
    std::signal(SIGTERM, signalHandler);
    std::signal(SIGINT, signalHandler);

    SystemMode currentMode = SystemMode::INIT;

    // Create Communication Manager in main scope.
    CommunicationManager communicationManager;

    std::cout << "[SYSTEM] System Manager started"
              << std::endl;

    std::cout << "[SYSTEM] Mode: "
              << modeToString(currentMode)
              << std::endl;

    if (performInitialization(communicationManager))
    {
    	currentMode = SystemMode::APPLICATION;
 
    	// Initialize application UART.
	if (communicationManager.initializeUART("/dev/serial0", 115200))
	{
		std::cout << "[SYSTEM] UART initialized successfully"
                  << std::endl;
		
		communicationManager.startUARTReceiver();
    	}
    	else
    	{
        	std::cerr << "[SYSTEM] WARNING: UART initialization failed"
                  << std::endl;
    	}
    }
    else
    {
    	currentMode = SystemMode::FAIL;
    }

    std::cout << "[SYSTEM] Mode: "
              << modeToString(currentMode)
              << std::endl;

    HealthMonitor healthMonitor;

    while (running)
    {
        if (currentMode == SystemMode::APPLICATION)
        {
            // Existing system health monitoring.
            healthMonitor.checkSystemHealth();

            // Ethernet monitoring.
            communicationManager.monitor();

	    // Process UART messages.
	    // communicationManager.processUART();
	    
	    // Print UART Statistics
	    communicationManager.printUARTStatistics();
        }

        // Five-second monitoring interval.
        for (int i = 0; i < 5 && running; ++i)
        {
            std::this_thread::sleep_for(
                std::chrono::seconds(1)
            );
        }
    }

    std::cout << "[SYSTEM] System Manager stopped"
              << std::endl;

    communicationManager.stopUARTReceiver();
    communicationManager.closeUART();
    return 0;
}
