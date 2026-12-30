#include "uart_driver.h"

#include <cerrno>
#include <fcntl.h>
#include <poll.h>
#include <termios.h>
#include <unistd.h>

UARTDriver::UARTDriver() : fd_(-1)
{
}

UARTDriver::~UARTDriver()
{
    closePort();
}

bool UARTDriver::openPort(const std::string& device, int baudRate)
{
    closePort();

    speed_t speed;

    switch (baudRate)
    {
        case 9600: speed = B9600; break;
        case 19200: speed = B19200; break;
        case 38400: speed = B38400; break;
        case 57600: speed = B57600; break;
        case 115200: speed = B115200; break;
        default: return false;
    }

    fd_ = open(device.c_str(), O_RDWR | O_NOCTTY | O_NONBLOCK);

    if (fd_ < 0)
        return false;

    struct termios options {};

    if (tcgetattr(fd_, &options) != 0)
    {
        closePort();
        return false;
    }

    cfmakeraw(&options);

    cfsetispeed(&options, speed);
    cfsetospeed(&options, speed);

    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8 | CLOCAL | CREAD;
    options.c_cflag &= ~(PARENB | CSTOPB | CRTSCTS);

    options.c_cc[VMIN] = 0;
    options.c_cc[VTIME] = 0;

    if (tcsetattr(fd_, TCSANOW, &options) != 0)
    {
        closePort();
        return false;
    }

    tcflush(fd_, TCIOFLUSH);

    return true;
}

ssize_t UARTDriver::transmit(const uint8_t* data, size_t length)
{
    if (fd_ < 0 || data == nullptr)
        return -1;

    size_t total = 0;

    while (total < length)
    {
        ssize_t written = write(fd_, data + total, length - total);

        if (written > 0)
        {
            total += static_cast<size_t>(written);
        }
        else if (written < 0 && errno == EINTR)
        {
            continue;
        }
        else if (written < 0 &&
                 (errno == EAGAIN || errno == EWOULDBLOCK))
        {
            struct pollfd pfd {fd_, POLLOUT, 0};

            if (poll(&pfd, 1, 1000) <= 0)
                return -1;
        }
        else
        {
            return -1;
        }
    }

    return static_cast<ssize_t>(total);
}

ssize_t UARTDriver::receive(
    uint8_t* buffer,
    size_t length,
    int timeoutMs)
{
    if (fd_ < 0 || buffer == nullptr)
        return -1;

    struct pollfd pfd {fd_, POLLIN, 0};

    int result = poll(&pfd, 1, timeoutMs);

    if (result == 0)
        return 0;

    if (result < 0)
        return -1;

    if (pfd.revents & (POLLERR | POLLHUP | POLLNVAL))
        return -1;

    return read(fd_, buffer, length);
}

void UARTDriver::closePort()
{
    if (fd_ >= 0)
    {
        close(fd_);
        fd_ = -1;
    }
}

bool UARTDriver::isOpen() const
{
    return fd_ >= 0;
}
