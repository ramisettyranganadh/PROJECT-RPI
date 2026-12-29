#include "communication_manager.h"

#include <iostream>
#include <fstream>
#include <string>
#include <ifaddrs.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/stat.h>

CommunicationManager::CommunicationManager(
    const std::string& ethernetInterface)
    : ethernetInterface_(ethernetInterface)
{
}

bool CommunicationManager::ethernetExists() const
{
    struct stat info {};

    std::string path =
        "/sys/class/net/" + ethernetInterface_;

    return stat(path.c_str(), &info) == 0;
}

bool CommunicationManager::ethernetConnected() const
{
    std::string path =
        "/sys/class/net/" + ethernetInterface_ + "/carrier";

    std::ifstream file(path);

    int carrier = 0;

    if (!(file >> carrier))
    {
        return false;
    }

    return carrier == 1;
}

std::string CommunicationManager::getIPv4Address() const
{
    struct ifaddrs* interfaces = nullptr;

    if (getifaddrs(&interfaces) != 0)
    {
        return "UNAVAILABLE";
    }

    std::string address = "NOT_ASSIGNED";

    for (struct ifaddrs* entry = interfaces;
         entry != nullptr;
         entry = entry->ifa_next)
    {
        if (entry->ifa_addr == nullptr)
            continue;

        if (entry->ifa_addr->sa_family != AF_INET)
            continue;

        if (ethernetInterface_ != entry->ifa_name)
            continue;

        char buffer[INET_ADDRSTRLEN] = {};

        auto* ipv4 =
            reinterpret_cast<struct sockaddr_in*>(
                entry->ifa_addr
            );

        if (inet_ntop(
                AF_INET,
                &ipv4->sin_addr,
                buffer,
                sizeof(buffer)))
        {
            address = buffer;
        }

        break;
    }

    freeifaddrs(interfaces);

    return address;
}

bool CommunicationManager::initialize()
{
    std::cout
        << "[COMM] Initializing Communication Manager"
        << std::endl;

    if (!ethernetExists())
    {
        std::cout
            << "[COMM] Ethernet interface "
            << ethernetInterface_
            << " not found"
            << std::endl;

        return false;
    }

    std::cout
        << "[COMM] Ethernet interface detected: "
        << ethernetInterface_
        << std::endl;

    return true;
}

void CommunicationManager::checkCommunicationStatus()
{
    if (!ethernetExists())
    {
        std::cout
            << "[COMM] Ethernet: INTERFACE_NOT_FOUND"
            << std::endl;

        return;
    }

    bool connected = ethernetConnected();

    std::cout
        << "[COMM] Ethernet Link: "
        << (connected ? "UP" : "DOWN")
        << std::endl;

    std::cout
        << "[COMM] IPv4 Address: "
        << getIPv4Address()
        << std::endl;
}
