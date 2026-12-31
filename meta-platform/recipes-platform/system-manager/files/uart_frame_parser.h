#ifndef UART_FRAME_PARSER_H
#define UART_FRAME_PARSER_H
 
#include "uart_protocol.h"
 
#include <cstddef>
#include <cstdint>
#include <vector>
 
class UARTFrameParser
{
public:
    std::vector<UARTFrame> process(
        const uint8_t* data,
        size_t length
    );
 
    void reset();
 
private:
    std::vector<uint8_t> buffer_;
};
 
#endif
