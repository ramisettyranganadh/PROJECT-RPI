#ifndef UART_PROTOCOL_H
#define UART_PROTOCOL_H
 
#include <cstddef>
#include <cstdint>
#include <vector>
 
enum class UARTCommand : uint8_t
{
    PING           = 0x01,
    GET_STATUS     = 0x02,
    GET_VERSION    = 0x03,
    ENTER_DATALOAD = 0x10,
 
    ACK            = 0x80,
    NACK           = 0x81
};
 
struct UARTFrame
{
    uint8_t command;
    std::vector<uint8_t> payload;
};
 
class UARTProtocol
{
public:
    static constexpr uint8_t SOF1 = 0xAA;
    static constexpr uint8_t SOF2 = 0x55;
    static constexpr size_t MAX_PAYLOAD = 256;
 
    static uint16_t calculateCRC(
        const uint8_t* data,
        size_t length
    );
 
    static std::vector<uint8_t> encode(
        const UARTFrame& frame
    );
 
    static bool decode(
        const std::vector<uint8_t>& data,
        UARTFrame& frame
    );
};
 
#endif
