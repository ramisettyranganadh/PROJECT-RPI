#include "uart_frame_parser.h"
#include <array> 
#include <algorithm>
 
std::vector<UARTFrame> UARTFrameParser::process(
    const uint8_t* data,
    size_t length)
{
    std::vector<UARTFrame> frames;
 
    if (data == nullptr || length == 0)
        return frames;
 
    buffer_.insert(buffer_.end(), data, data + length);
 
    while (buffer_.size() >= 2)
    {
        // Find start-of-frame marker.
	const std::array<uint8_t, 2> sof = {
    		UARTProtocol::SOF1,
    		UARTProtocol::SOF2
	};

	auto it = std::search(
    		buffer_.begin(),
    		buffer_.end(),
    		sof.begin(),
    		sof.end()
	);
 
	if (it == buffer_.end())
	{
    		// Preserve a possible first SOF byte across UART reads.
    		if (!buffer_.empty() &&
        		buffer_.back() == UARTProtocol::SOF1)
    		{
        		buffer_.assign(1, UARTProtocol::SOF1);
    		}
    		else
    		{
        		buffer_.clear();
    		}
 
    		break;
	}

        buffer_.erase(buffer_.begin(), it);
 
        if (buffer_.size() < 5)
            break;
 
        uint16_t payloadLength =
            static_cast<uint16_t>(buffer_[3]) |
            (static_cast<uint16_t>(buffer_[4]) << 8);
 
        if (payloadLength > UARTProtocol::MAX_PAYLOAD)
        {
            buffer_.erase(buffer_.begin());
            continue;
        }
 
        size_t frameLength =
            static_cast<size_t>(payloadLength) + 7;
 
        if (buffer_.size() < frameLength)
            break;
 
        std::vector<uint8_t> candidate(
            buffer_.begin(),
            buffer_.begin() + frameLength
        );
 
        UARTFrame frame {};
 
        if (UARTProtocol::decode(candidate, frame))
        {
            frames.push_back(frame);
 
            buffer_.erase(
                buffer_.begin(),
                buffer_.begin() + frameLength
            );
        }
        else
        {
            // Discard one byte and search again.
            buffer_.erase(buffer_.begin());
        }
    }
 
    return frames;
}
 
void UARTFrameParser::reset()
{
    buffer_.clear();
}
