#pragma once

#include <string>
#include <stdexcept>

#include "message.hpp"

namespace protocol 
{
	std::string serializeMessage(const Message& message);

	class DeserializationError : public std::runtime_error
	{
	public:
		explicit DeserializationError(const std::string& message) : std::runtime_error(message)
		{

		}
	};

	Message deserializeMessage(const std::string& jsonText);
}