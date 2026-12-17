#pragma once

#include <cstdint>
#include <stdexcept>
#include <vector>
#include <string_view>

namespace protocol {
	/// Исключение, выбрасываемое при ошибках кодирования или декодирования кадра.
	class FrameError : public std::runtime_error {
	public:
		using std::runtime_error::runtime_error;
	};

	std::vector<std::uint8_t> encodeFrame(std::string_view payload);
}