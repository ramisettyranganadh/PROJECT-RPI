#ifndef UART_DRIVER_H
#define UART_DRIVER_H

#include <cstddef>
#include <cstdint>
#include <string>
#include <sys/types.h>

class UARTDriver
{
public:
    UARTDriver();
    ~UARTDriver();

    UARTDriver(const UARTDriver&) = delete;
    UARTDriver& operator=(const UARTDriver&) = delete;

    bool openPort(const std::string& device, int baudRate);
    ssize_t transmit(const uint8_t* data, size_t length);
    ssize_t receive(uint8_t* buffer, size_t length, int timeoutMs);
    void closePort();

    bool isOpen() const;

private:
    int fd_;
};

#endif
