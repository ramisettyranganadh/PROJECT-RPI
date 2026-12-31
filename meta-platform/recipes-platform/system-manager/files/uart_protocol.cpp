#include "uart_protocol.h"
 
uint16_t UARTProtocol::calculateCRC(
    const uint8_t* data,
    size_t length)
{
    uint16_t crc = 0xFFFF;
 
    for (size_t i = 0; i < length; ++i)
    {
        crc ^= static_cast<uint16_t>(data[i]) << 8;
 
        for (int bit = 0; bit < 8; ++bit)
        {
            if (crc & 0x8000)
                crc = static_cast<uint16_t>((crc << 1) ^ 0x1021);
            else
                crc = static_cast<uint16_t>(crc << 1);
        }
    }
 
    return crc;
}
 
std::vector<uint8_t> UARTProtocol::encode(
    const UARTFrame& frame)
{
    if (frame.payload.size() > MAX_PAYLOAD)
        return {};
 
    std::vector<uint8_t> data;
 
    data.push_back(SOF1);
    data.push_back(SOF2);
    data.push_back(frame.command);
 
    uint16_t length =
        static_cast<uint16_t>(frame.payload.size());
 
    data.push_back(static_cast<uint8_t>(length & 0xFF));
    data.push_back(static_cast<uint8_t>((length >> 8) & 0xFF));
 
    data.insert(
        data.end(),
        frame.payload.begin(),
        frame.payload.end()
    );
 
    uint16_t crc = calculateCRC(
        data.data() + 2,
        data.size() - 2
    );
 
    data.push_back(static_cast<uint8_t>(crc & 0xFF));
    data.push_back(static_cast<uint8_t>((crc >> 8) & 0xFF));
 
    return data;
}
 
bool UARTProtocol::decode(
    const std::vector<uint8_t>& data,
    UARTFrame& frame)
{
    if (data.size() < 7)
        return false;
 
    if (data[0] != SOF1 || data[1] != SOF2)
        return false;
 
    uint16_t length =
        static_cast<uint16_t>(data[3]) |
        (static_cast<uint16_t>(data[4]) << 8);
 
    if (length > MAX_PAYLOAD)
        return false;
 
    if (data.size() != static_cast<size_t>(length) + 7)
        return false;
 
    uint16_t receivedCRC =
        static_cast<uint16_t>(data[data.size() - 2]) |
        (static_cast<uint16_t>(data[data.size() - 1]) << 8);
 
    uint16_t calculatedCRC = calculateCRC(
        data.data() + 2,
        data.size() - 4
    );
 
    if (receivedCRC != calculatedCRC)
        return false;
 
    frame.command = data[2];
 
    frame.payload.assign(
        data.begin() + 5,
        data.end() - 2
    );
 
    return true;
}
