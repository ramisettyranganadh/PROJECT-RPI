#ifndef COMMUNICATION_MANAGER_H
#define COMMUNICATION_MANAGER_H

#include <string>

class CommunicationManager
{
public:
    explicit CommunicationManager(
        const std::string& ethernetInterface = "eth0"
    );

    bool initialize();

    void checkCommunicationStatus();

private:
    std::string ethernetInterface_;

    bool ethernetExists() const;
    bool ethernetConnected() const;
    std::string getIPv4Address() const;
};

#endif
