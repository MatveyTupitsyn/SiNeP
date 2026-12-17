#include "protocol/frame_codec.hpp"


namespace protocol {
	namespace {
		inline constexpr std::uint32_t MAX_FRAME_SIZE = 1024 * 1024;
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

		for (const char& symbol : payload) {
			const auto byte = static_cast<unsigned char>(symbol);
			frame.push_back(static_cast<std::uint8_t>(byte));
		}

		return frame;
	}
}