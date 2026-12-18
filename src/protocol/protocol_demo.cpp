#include <iostream>

#include "protocol/message.hpp"
#include "protocol/message_serializer.hpp"
#include "protocol/frame_codec.hpp"

#include <cassert>
#include <string>
#include <string_view>
#include <iomanip>
#include <cstddef>

int main()
{
	

	bool a = false;
	try
	{
		std::vector<std::uint8_t> frame1 = { 0x00, 0x10, 0x00, 0x01 };


		const std::string_view combinedView(
			reinterpret_cast<const char*>(frame1.data()),
			frame1.size()
		);

		protocol::FrameDecoder decoder;

		auto result = decoder.feed(combinedView);
	}
	catch (const protocol::FrameError& e)
	{
		a = true;
	}

	assert(a);

	return 0;
}