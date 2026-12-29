#ifndef HEALTH_MONITOR_H
#define HEALTH_MONITOR_H

#include <cstdint>

class HealthMonitor
{
public:
    void checkSystemHealth();

private:
    void checkCPUTemperature();
    void checkMemory();
    void checkStorage();
    void checkEthernet();
    void checkUptime();
};

#endif
