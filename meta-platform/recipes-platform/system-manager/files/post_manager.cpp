#include "post_manager.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <sys/statvfs.h>
#include <sys/stat.h>
#include <unistd.h>

void PostManager::addResult(
    const std::string& id,
    const std::string& description,
    PostSeverity severity,
    bool passed,
    const std::string& details)
{
    results.push_back({
        id,
        description,
        severity,
        passed,
        details
    });

    std::cout
        << "[POST] "
        << id
        << " "
        << (passed ? "PASS" : "FAIL")
        << " : "
        << description
        << " : "
        << details
        << std::endl;
}

void PostManager::checkCPU()
{
    std::ifstream file("/proc/cpuinfo");

    bool passed = file.good();

    addResult(
        "POST-001",
        "CPU Information",
        PostSeverity::CRITICAL,
        passed,
        passed ? "CPU information accessible"
               : "Cannot access /proc/cpuinfo"
    );
}

void PostManager::checkMemory()
{
    std::ifstream file("/proc/meminfo");

    std::string line;
    unsigned long memoryKB = 0;

    while (std::getline(file, line))
    {
        if (line.find("MemAvailable:") == 0)
        {
            std::istringstream stream(line.substr(13));
            stream >> memoryKB;
            break;
        }
    }

    bool passed = memoryKB >= 128 * 1024;

    addResult(
        "POST-002",
        "Available Memory",
        PostSeverity::CRITICAL,
        passed,
        "Available RAM: " +
        std::to_string(memoryKB / 1024) + " MB"
    );
}

void PostManager::checkRootFilesystem()
{
    bool passed = (access("/", W_OK) == 0);

    addResult(
        "POST-003",
        "Root Filesystem",
        PostSeverity::CRITICAL,
        passed,
        passed ? "Root filesystem writable"
               : "Root filesystem not writable"
    );
}

void PostManager::checkStorage()
{
    struct statvfs fs {};

    bool passed = false;
    unsigned long long availableMB = 0;

    if (statvfs("/", &fs) == 0)
    {
        unsigned long long availableBytes =
            static_cast<unsigned long long>(fs.f_bavail) *
            fs.f_frsize;

        availableMB = availableBytes / (1024 * 1024);

        passed = availableMB >= 100;
    }

    addResult(
        "POST-004",
        "Storage Availability",
        PostSeverity::CRITICAL,
        passed,
        "Available storage: " +
        std::to_string(availableMB) + " MB"
    );
}

void PostManager::checkEthernet()
{
    struct stat info {};

    bool passed =
        (stat("/sys/class/net/eth0", &info) == 0);

    addResult(
        "POST-005",
        "Ethernet Interface",
        PostSeverity::WARNING,
        passed,
        passed ? "eth0 detected"
               : "eth0 not detected"
    );
}

void PostManager::checkUptime()
{
    std::ifstream file("/proc/uptime");

    double uptime = 0;

    bool passed = static_cast<bool>(file >> uptime);

    addResult(
        "POST-006",
        "System Uptime",
        PostSeverity::INFO,
        passed,
        "Uptime: " + std::to_string(uptime) + " seconds"
    );
}

bool PostManager::runAllTests()
{
    results.clear();

    std::cout << "[POST] Starting Power-On Self-Test"
              << std::endl;

    checkCPU();
    checkMemory();
    checkRootFilesystem();
    checkStorage();
    checkEthernet();
    checkUptime();

    bool criticalPassed = true;

    for (const auto& result : results)
    {
        if (result.severity == PostSeverity::CRITICAL &&
            !result.passed)
        {
            criticalPassed = false;
        }
    }

    std::cout
        << "[POST] Overall Result: "
        << (criticalPassed ? "PASS" : "FAIL")
        << std::endl;

    return criticalPassed;
}
