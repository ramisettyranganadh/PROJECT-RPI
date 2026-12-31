#include "communication_manager.h"

#include <iostream>
#include <fstream>
#include <ifaddrs.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <sys/socket.h>
#include "uart_protocol.h"

CommunicationManager::CommunicationManager(
    const std::string& interfaceName)
    : interfaceName_(interfaceName)
{
}

bool CommunicationManager::initialize()
{
    std::cout << "[COMM] Communication Manager initialized"
              << std::endl;

    return true;
}

bool CommunicationManager::isEthernetConnected() const
{
    std::ifstream carrierFile(
        "/sys/class/net/" + interfaceName_ + "/carrier");

    int carrier = 0;

    if (!(carrierFile >> carrier))
    {
        return false;
    }

    return carrier == 1;
}

std::string CommunicationManager::getIPAddress() const
{
    struct ifaddrs* interfaces = nullptr;

    if (getifaddrs(&interfaces) != 0)
    {
        return "N/A";
    }

    std::string ipAddress = "N/A";

    for (struct ifaddrs* iface = interfaces;
         iface != nullptr;
         iface = iface->ifa_next)
    {
        if (iface->ifa_addr == nullptr)
            continue;

        if (interfaceName_ == iface->ifa_name &&
            iface->ifa_addr->sa_family == AF_INET)
        {
            char address[INET_ADDRSTRLEN];

            auto* ipv4 =
                reinterpret_cast<struct sockaddr_in*>(
                    iface->ifa_addr);

            if (inet_ntop(AF_INET,
                          &ipv4->sin_addr,
                          address,
                          sizeof(address)) != nullptr)
            {
                ipAddress = address;
            }

            break;
        }
    }

    freeifaddrs(interfaces);

    return ipAddress;
}

void CommunicationManager::monitor() const
{
    bool connected = isEthernetConnected();

    std::cout << "[COMM] Ethernet Link: "
              << (connected ? "UP" : "DOWN")
              << std::endl;

    std::cout << "[COMM] IPv4 Address: "
              << getIPAddress()
              << std::endl;
}

bool CommunicationManager::initializeUART(
    const std::string& device,
    int baudRate)
{
    if (!uart_.openPort(device, baudRate))
    {
        std::cerr << "[COMM] UART initialization failed: "
                  << device << std::endl;
        return false;
    }

    std::cout << "[COMM] UART initialized: "
              << device
              << " Baud: " << baudRate
              << std::endl;

    return true;
}

bool CommunicationManager::sendUART(const std::string& message)
{
    if (!uart_.isOpen())
        return false;

    ssize_t written = uart_.transmit(
        reinterpret_cast<const uint8_t*>(message.data()),
        message.size()
    );

    return written == static_cast<ssize_t>(message.size());
}

std::string CommunicationManager::receiveUART(int timeoutMs)
{
    if (!uart_.isOpen())
        return "";

    uint8_t buffer[256] = {};

    ssize_t received = uart_.receive(
        buffer,
        sizeof(buffer),
        timeoutMs
    );

    if (received <= 0)
        return "";

    return std::string(
        reinterpret_cast<char*>(buffer),
        static_cast<size_t>(received)
    );
}

void CommunicationManager::processUART()
{
    if (!uart_.isOpen())
        return;
 
    uint8_t buffer[256] = {};
 
    // Short timeout to avoid blocking System Manager.
    ssize_t received = uart_.receive(
        buffer,
        sizeof(buffer),
        10
    );
 
    if (received <= 0)
        return;
    if (received < 0)
    {
	    ++uartRxErrors_;
	    return;
    }
    
    if (received == 0)
    {
	    // Normal receive timeout, not an error.
	    return;
    }
    
    uartRxBytes_ += static_cast<uint64_t>(received);

    auto frames = uartParser_.process(
        buffer,
        static_cast<size_t>(received)
    );

    uartValidFrames_ += static_cast<uint64_t>(frames.size());

    for (const auto& frame : frames)
    {
        std::cout << "[COMM] UART Frame Received"
                  << std::endl;
 
        std::cout << "[COMM] Command: 0x"
                  << std::hex
                  << static_cast<int>(frame.command)
                  << std::dec
                  << std::endl;
 
        std::cout << "[COMM] Payload Length: "
                  << frame.payload.size()
                  << std::endl;

	handleUARTFrame(frame);
    }
}

bool CommunicationManager::startUARTReceiver()
{
    if (!uart_.isOpen())
        return false;
 
    if (uartRunning_)
        return true;
 
    uartRunning_ = true;
 
    uartThread_ = std::thread(
        &CommunicationManager::uartReceiveLoop,
        this
    );
 
    std::cout << "[COMM] UART receiver started"
              << std::endl;
 
    return true;
}
 
void CommunicationManager::stopUARTReceiver()
{
    uartRunning_ = false;
 
    if (uartThread_.joinable())
        uartThread_.join();
 
    std::cout << "[COMM] UART receiver stopped"
              << std::endl;
}
 
void CommunicationManager::uartReceiveLoop()
{
    while (uartRunning_)
    {
        processUART();
 
        std::this_thread::sleep_for(
            std::chrono::milliseconds(10)
        );
    }
}

void CommunicationManager::handleUARTFrame(const UARTFrame& frame)
{
    UARTFrame response {};

    switch (static_cast<UARTCommand>(frame.command))
    {
        case UARTCommand::PING:
        {
            std::cout << "[COMM] PING received" << std::endl;

            response.command =
                static_cast<uint8_t>(UARTCommand::ACK);

            response.payload = {
                static_cast<uint8_t>(UARTCommand::PING)
            };

            break;
        }

        case UARTCommand::GET_STATUS:
        {
            std::cout << "[COMM] GET_STATUS received" << std::endl;

            response.command =
                static_cast<uint8_t>(UARTCommand::ACK);

            // Temporary status: APPLICATION mode.
            response.payload = {
                static_cast<uint8_t>(UARTCommand::GET_STATUS),
                0x01
            };

            break;
        }

        case UARTCommand::GET_VERSION:
        {
            std::cout << "[COMM] GET_VERSION received" << std::endl;

            response.command =
                static_cast<uint8_t>(UARTCommand::ACK);

            response.payload = {
                static_cast<uint8_t>(UARTCommand::GET_VERSION),
                0x01,
                0x00
            };

            break;
        }

        default:
        {
            std::cout << "[COMM] Unsupported command: 0x"
                      << std::hex
                      << static_cast<int>(frame.command)
                      << std::dec
                      << std::endl;

            response.command =
                static_cast<uint8_t>(UARTCommand::NACK);

            response.payload = {frame.command};

            break;
        }
    }

    auto encoded = UARTProtocol::encode(response);

    if (encoded.empty())
    {
        std::cerr << "[COMM] Response encoding failed"
                  << std::endl;
        return;
    }

    ssize_t sent = uart_.transmit(
        encoded.data(),
        encoded.size()
    );

    if (sent > 0)
    {
    	uartTxBytes_ += static_cast<uint64_t>(sent);
    }
    
    if (sent != static_cast<ssize_t>(encoded.size()))
    {
	    ++uartTxErrors_;
	    
	    std::cerr << "[COMM] UART response transmission failed"
              << std::endl;
    }
}

void CommunicationManager::printUARTStatistics() const
{
    std::cout
        << "[COMM][UART][STATS] RX Bytes: "
        << uartRxBytes_.load()
        << " TX Bytes: "
        << uartTxBytes_.load()
        << " Valid Frames: "
        << uartValidFrames_.load()
        << " RX Errors: "
        << uartRxErrors_.load()
        << " TX Errors: "
        << uartTxErrors_.load()
        << std::endl;
}

void CommunicationManager::closeUART()
{
    uart_.closePort();
}

CommunicationManager::~CommunicationManager()
{
    stopUARTReceiver();
    closeUART();
}
