#ifndef COMMUNICATION_MANAGER_H
#define COMMUNICATION_MANAGER_H

#include <string>
#include <atomic>
#include <thread>
#include "uart_driver.h"
#include "uart_frame_parser.h"

class CommunicationManager
{
public:
    explicit CommunicationManager(
        const std::string& interfaceName = "eth0");

    ~CommunicationManager();

    bool initialize();

    bool isEthernetConnected() const;

    std::string getIPAddress() const;

    void monitor() const;

    bool initializeUART(const std::string& device = "/dev/serial0", int baudRate = 115200);
    
    bool sendUART(const std::string& message);
    
    std::string receiveUART(int timeoutMs);
    
    void processUART();

    bool startUARTReceiver();
    
    void stopUARTReceiver();

    void closeUART();
 
private:
    std::string interfaceName_;
    std::atomic<bool> uartRunning_{false};
    std::thread uartThread_;

    UARTDriver uart_;

    UARTFrameParser uartParser_;

    void uartReceiveLoop();

    void handleUARTFrame(const UARTFrame& frame);
};

#endif
