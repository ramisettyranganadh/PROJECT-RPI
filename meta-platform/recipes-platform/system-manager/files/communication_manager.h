#ifndef COMMUNICATION_MANAGER_H
#define COMMUNICATION_MANAGER_H

#include <string>

class CommunicationManager
{
public:
    explicit CommunicationManager(
        const std::string& interfaceName = "eth0");

    bool initialize();

    bool isEthernetConnected() const;

    std::string getIPAddress() const;

    void monitor() const;

private:
    std::string interfaceName_;
};

#endif
