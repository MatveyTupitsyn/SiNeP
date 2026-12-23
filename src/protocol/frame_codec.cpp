#include <utility>
#include <cstddef>

#include "protocol/frame_codec.hpp"


namespace protocol {



	std::vector<std::string> FrameDecoder::feed(std::string_view bytes) {
		for (char symbol : bytes) {
			const auto byte = static_cast<unsigned char>(symbol);
			buffer_.push_back(static_cast<std::uint8_t>(byte));
		}

		std::vector<std::string> messages;

		while (buffer_.size() >= protocol::FRAME_HEADER_SIZE)
		{
			const std::uint32_t payloadSize = 
				static_cast<std::uint32_t>(buffer_[0]) << 24 |
				static_cast<std::uint32_t>(buffer_[1]) << 16 |
				static_cast<std::uint32_t>(buffer_[2]) << 8  |
				static_cast<std::uint32_t>(buffer_[3]);

			if (payloadSize == 0)
				throw FrameError("Frame is empty");

			if (payloadSize > MAX_FRAME_SIZE)
				throw FrameError("Frame is too large");

			const std::size_t fullFrameSize = protocol::FRAME_HEADER_SIZE + payloadSize;

			if (buffer_.size() < fullFrameSize)
				break;

			const char* payloadData = reinterpret_cast<const char*>(buffer_.data() + protocol::FRAME_HEADER_SIZE);
			std::string payload(payloadData, payloadSize);

			messages.push_back(std::move(payload));

			buffer_.erase(buffer_.begin(), buffer_.begin() + static_cast<std::ptrdiff_t>(fullFrameSize));
		}

		return messages;
	}
	


	void FrameDecoder::reset() noexcept {
		buffer_.clear();
	}



	std::vector<std::uint8_t> encodeFrame(std::string_view payload) {
		if (payload.size() > MAX_FRAME_SIZE)
			throw FrameError("Payload is too large");

		if (payload.empty())
			throw FrameError("Payload cannot be empty");

		const std::uint32_t payloadSize = static_cast<std::uint32_t>(payload.size());

		std::vector<std::uint8_t> frame;
		frame.reserve(4 + payload.size());

		frame.push_back(static_cast<std::uint8_t>((payloadSize >> 24) & 0xFF));
		frame.push_back(static_cast<std::uint8_t>((payloadSize >> 16) & 0xFF));
		frame.push_back(static_cast<std::uint8_t>((payloadSize >> 8)  & 0xFF));
		frame.push_back(static_cast<std::uint8_t>((payloadSize)       & 0xFF));

		for (char symbol : payload) {
			const auto byte = static_cast<unsigned char>(symbol);
			frame.push_back(static_cast<std::uint8_t>(byte));
		}

		return frame;
	}
}