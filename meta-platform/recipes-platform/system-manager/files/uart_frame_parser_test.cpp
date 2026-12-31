#include "uart_frame_parser.h"
 
#include <iostream>
#include <vector>
#include <string>
 
static int passed = 0;
static int failed = 0;
 
void check(bool condition, const std::string& name)
{
    std::cout << (condition ? "[PASS] " : "[FAIL] ")
              << name << std::endl;
 
    condition ? ++passed : ++failed;
}
 
int main()
{
    UARTFrameParser parser;
 
    UARTFrame ping {
        static_cast<uint8_t>(UARTCommand::PING),
        {}
    };
 
    UARTFrame status {
        static_cast<uint8_t>(UARTCommand::GET_STATUS),
        {0x10, 0x20, 0x30}
    };
 
    auto pingData = UARTProtocol::encode(ping);
    auto statusData = UARTProtocol::encode(status);
 
    // TEST 1: Complete frame
    auto frames = parser.process(
        pingData.data(),
        pingData.size()
    );
 
    check(
        frames.size() == 1 &&
        frames[0].command == ping.command,
        "Complete frame"
    );
 
    parser.reset();
 
    // TEST 2: Fragmented frame
    frames = parser.process(
        statusData.data(),
        3
    );
 
    bool firstChunkEmpty = frames.empty();
 
    frames = parser.process(
        statusData.data() + 3,
        statusData.size() - 3
    );
 
    check(
        firstChunkEmpty &&
        frames.size() == 1 &&
        frames[0].payload == status.payload,
        "Fragmented frame"
    );
 
    parser.reset();
 
    // TEST 3: SOF split across reads
    frames = parser.process(
        pingData.data(),
        1
    );
 
    bool sofChunkEmpty = frames.empty();
 
    frames = parser.process(
        pingData.data() + 1,
        pingData.size() - 1
    );
 
    check(
        sofChunkEmpty &&
        frames.size() == 1 &&
        frames[0].command == ping.command,
        "SOF split across reads"
    );
 
    parser.reset();
 
    // TEST 4: Multiple frames
    std::vector<uint8_t> combined = pingData;
 
    combined.insert(
        combined.end(),
        statusData.begin(),
        statusData.end()
    );
 
    frames = parser.process(
        combined.data(),
        combined.size()
    );
 
    check(
        frames.size() == 2 &&
        frames[0].command == ping.command &&
        frames[1].command == status.command,
        "Multiple frames"
    );
 
    parser.reset();
 
    // TEST 5: Invalid CRC
    auto badCRC = pingData;
    badCRC.back() ^= 0xFF;
 
    frames = parser.process(
        badCRC.data(),
        badCRC.size()
    );
 
    check(
        frames.empty(),
        "Invalid CRC rejection"
    );
 
    parser.reset();
 
    // TEST 6: Oversized payload
    std::vector<uint8_t> oversized = {
        0xAA, 0x55, 0x01, 0x01, 0x01
    };
 
    frames = parser.process(
        oversized.data(),
        oversized.size()
    );
 
    check(
        frames.empty(),
        "Oversized payload rejection"
    );
 
    parser.reset();
 
    // TEST 7: Recovery after corrupted data
    std::vector<uint8_t> corrupted = {
        0x00, 0xFF, 0x12, 0x34
    };
 
    corrupted.insert(
        corrupted.end(),
        pingData.begin(),
        pingData.end()
    );
 
    frames = parser.process(
        corrupted.data(),
        corrupted.size()
    );
 
    check(
        frames.size() == 1 &&
        frames[0].command == ping.command,
        "Recovery after corrupted data"
    );
 
    std::cout << "===================================="
              << std::endl;
 
    std::cout << "Passed: " << passed
              << " Failed: " << failed
              << std::endl;
 
    return failed == 0 ? 0 : 1;
}
