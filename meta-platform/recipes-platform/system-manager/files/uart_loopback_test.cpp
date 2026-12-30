#include "uart_driver.h"

#include <iostream>
#include <cstdint>
#include <cstring>
#include <string>

int main()
{
    UARTDriver uart;

    const std::string device = "/dev/serial0";
    const std::string message = "RPI5_UART_LOOPBACK_TEST";

    std::cout << "[UART] Opening " << device << std::endl;

    if (!uart.openPort(device, 115200))
    {
        std::cerr << "[UART] ERROR: Cannot open UART" << std::endl;
        return 1;
    }

    std::cout << "[UART] UART opened at 115200 baud" << std::endl;

    ssize_t sent = uart.transmit(
        reinterpret_cast<const uint8_t*>(message.data()),
        message.size()
    );

    if (sent != static_cast<ssize_t>(message.size()))
    {
        std::cerr << "[UART] ERROR: Transmission failed" << std::endl;
        return 1;
    }

    std::cout << "[UART] TX: " << message << std::endl;

    uint8_t buffer[128] = {};

    ssize_t received = uart.receive(
        buffer,
        sizeof(buffer),
        2000
    );

    if (received <= 0)
    {
        std::cerr << "[UART] ERROR: No response received" << std::endl;
        return 1;
    }

    std::string response(
        reinterpret_cast<char*>(buffer),
        static_cast<size_t>(received)
    );

    std::cout << "[UART] RX: " << response << std::endl;

    if (response == message)
    {
        std::cout << "[UART] LOOPBACK TEST PASSED" << std::endl;
        return 0;
    }

    std::cerr << "[UART] LOOPBACK TEST FAILED" << std::endl;
    return 1;
}
