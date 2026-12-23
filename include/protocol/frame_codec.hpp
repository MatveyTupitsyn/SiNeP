#pragma once

#include <cstdint>
#include <stdexcept>
#include <vector>
#include <string_view>


namespace protocol {
	inline constexpr std::size_t FRAME_HEADER_SIZE = sizeof(std::uint32_t);
	inline constexpr std::uint32_t MAX_FRAME_SIZE  = 1024 * 1024;

	/// Исключение, выбрасываемое при ошибках кодирования или декодирования кадра.	
	class FrameError : public std::runtime_error {
	public:
		using std::runtime_error::runtime_error;
	};

	
	class FrameDecoder {
	public:
		std::vector<std::string> feed(std::string_view bytes);

		void reset() noexcept;

	private:
		std::vector<std::uint8_t> buffer_;
	};


	std::vector<std::uint8_t> encodeFrame(std::string_view payload);
}