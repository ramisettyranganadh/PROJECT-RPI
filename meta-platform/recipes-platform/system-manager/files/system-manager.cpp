#include <iostream>
#include <csignal>
#include <atomic>
#include <chrono>
#include <thread>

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

    // Initial placeholder check.
    // Hardware diagnostics will be added later.
    return true;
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

    std::cout << "[SYSTEM] Mode: "
              << modeToString(currentMode)
              << std::endl;

    while (running)
    {
        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );
    }

    std::cout << "[SYSTEM] System Manager stopped"
              << std::endl;

    return 0;
}
