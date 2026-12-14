#pragma once
#include <string>
#include <cstdint>


namespace protocol
{
	struct Message
	{
		std::uint32_t version{ 1 };
		std::uint64_t message_id{ 0 };
		std::uint64_t timestamp{ 0 };
		std::string type{ "chat.message" };
		std::string sender;
		std::string recipient;
		std::string text;
	};
}