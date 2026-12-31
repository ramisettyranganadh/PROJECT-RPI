#include "uart_protocol.h" 
#include <iostream>
#include <vector>
#include <cstdint>
#include <string>
 
static int passed = 0;
static int failed = 0;
 
void check(bool condition, const std::string& testName)
{
    if (condition)
    {
        std::cout << "[PASS] " << testName << std::endl;
        ++passed;
    }
    else
    {
        std::cout << "[FAIL] " << testName << std::endl;
        ++failed;
    }
}
 
int main()
{
    std::cout << "========== UART PROTOCOL TEST =========="
              << std::endl;
 
    // TEST 1: CRC16 known test vector.
    const uint8_t crcInput[] = {
        '1', '2', '3', '4', '5', '6', '7', '8', '9'
    };
 
    check(
        UARTProtocol::calculateCRC(
            crcInput,
            sizeof(crcInput)
        ) == 0x29B1,
        "CRC16 CCITT-FALSE"
    );
 
    // TEST 2: PING frame encoding and decoding.
    UARTFrame ping {
        static_cast<uint8_t>(UARTCommand::PING),
        {}
    };
 
    auto encodedPing = UARTProtocol::encode(ping);
 
    UARTFrame decodedPing {};
 
    check(
        UARTProtocol::decode(encodedPing, decodedPing) &&
        decodedPing.command == ping.command &&
        decodedPing.payload.empty(),
        "PING encode/decode"
    );
 
    // TEST 3: Payload frame.
    UARTFrame payloadFrame {
        static_cast<uint8_t>(UARTCommand::GET_STATUS),
        {0x10, 0x20, 0x30, 0x40}
    };
 
    auto encodedPayload =
        UARTProtocol::encode(payloadFrame);
 
    UARTFrame decodedPayload {};
 
    check(
        UARTProtocol::decode(
            encodedPayload,
            decodedPayload
        ) &&
        decodedPayload.command == payloadFrame.command &&
        decodedPayload.payload == payloadFrame.payload,
        "Payload encode/decode"
    );
 
    // TEST 4: Corrupted CRC.
    auto corruptedFrame = encodedPayload;
 
    corruptedFrame.back() ^= 0xFF;
 
    UARTFrame corruptedResult {};
 
    check(
        !UARTProtocol::decode(
            corruptedFrame,
            corruptedResult
        ),
        "CRC corruption detection"
    );
 
    // TEST 5: Invalid SOF.
    auto invalidSOF = encodedPing;
 
    invalidSOF[0] = 0x00;
 
    UARTFrame invalidResult {};
 
    check(
        !UARTProtocol::decode(
            invalidSOF,
            invalidResult
        ),
        "Invalid SOF rejection"
    );
 
    // TEST 6: Oversized payload.
    UARTFrame oversizedFrame {
        static_cast<uint8_t>(UARTCommand::GET_STATUS),
        std::vector<uint8_t>(257, 0xAA)
    };
 
    check(
        UARTProtocol::encode(oversizedFrame).empty(),
        "Oversized payload rejection"
    );
 
    // TEST 7: Maximum payload.
    UARTFrame maxPayloadFrame {
        static_cast<uint8_t>(UARTCommand::GET_STATUS),
        std::vector<uint8_t>(256, 0x55)
    };
 
    auto encodedMax =
        UARTProtocol::encode(maxPayloadFrame);
 
    UARTFrame decodedMax {};
 
    check(
        UARTProtocol::decode(encodedMax, decodedMax) &&
        decodedMax.payload == maxPayloadFrame.payload,
        "Maximum payload support"
    );
 
    std::cout << "========================================"
              << std::endl;
 
    std::cout << "Passed: " << passed
              << " Failed: " << failed
              << std::endl;
 
    return failed == 0 ? 0 : 1;
}
