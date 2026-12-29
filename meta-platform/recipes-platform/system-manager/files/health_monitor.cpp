#include "health_monitor.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <sys/statvfs.h>

void HealthMonitor::checkCPUTemperature()
{
    std::ifstream file("/sys/class/thermal/thermal_zone0/temp");

    long temperature = 0;

    if (!(file >> temperature))
    {
        std::cout << "[HEALTH] CPU Temperature: UNAVAILABLE\n";
        return;
    }

    double temperatureC = temperature / 1000.0;

    std::cout << "[HEALTH] CPU Temperature: "
              << temperatureC << " C";

    if (temperatureC >= 75.0)
        std::cout << " [WARNING]";

    std::cout << std::endl;
}

void HealthMonitor::checkMemory()
{
    std::ifstream file("/proc/meminfo");
    std::string line;
    unsigned long availableKB = 0;

    while (std::getline(file, line))
    {
        if (line.rfind("MemAvailable:", 0) == 0)
        {
            std::istringstream stream(line.substr(13));
            stream >> availableKB;
            break;
        }
    }

    unsigned long availableMB = availableKB / 1024;

    std::cout << "[HEALTH] Available Memory: "
              << availableMB << " MB";

    if (availableMB < 256)
        std::cout << " [WARNING]";

    std::cout << std::endl;
}

void HealthMonitor::checkStorage()
{
    struct statvfs fs {};

    if (statvfs("/", &fs) != 0 || fs.f_blocks == 0)
    {
        std::cout << "[HEALTH] Storage: UNAVAILABLE\n";
        return;
    }

    double usedPercentage =
        100.0 * (fs.f_blocks - fs.f_bfree) / fs.f_blocks;

    std::cout << "[HEALTH] Root Filesystem Usage: "
              << usedPercentage << "%";

    if (usedPercentage >= 90.0)
        std::cout << " [WARNING]";

    std::cout << std::endl;
}

void HealthMonitor::checkEthernet()
{
    std::ifstream file("/sys/class/net/eth0/carrier");

    int carrier = 0;

    if (!(file >> carrier))
    {
        std::cout << "[HEALTH] Ethernet: UNAVAILABLE\n";
        return;
    }

    std::cout << "[HEALTH] Ethernet: "
              << (carrier == 1 ? "CONNECTED" : "DISCONNECTED");

    if (carrier != 1)
        std::cout << " [WARNING]";

    std::cout << std::endl;
}

void HealthMonitor::checkUptime()
{
    std::ifstream file("/proc/uptime");

    double uptime = 0;

    if (!(file >> uptime))
    {
        std::cout << "[HEALTH] Uptime: UNAVAILABLE\n";
        return;
    }

    std::cout << "[HEALTH] Uptime: "
              << uptime << " seconds"
              << std::endl;
}

void HealthMonitor::checkSystemHealth()
{
    std::cout << "[HEALTH] Starting health check"
              << std::endl;

    checkCPUTemperature();
    checkMemory();
    checkStorage();
    checkEthernet();
    checkUptime();
}
