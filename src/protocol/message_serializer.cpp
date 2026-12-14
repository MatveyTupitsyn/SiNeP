#include "protocol/message_serializer.hpp"

#include <nlohmann/json.hpp>

#include <cstdint>
#include <limits>
#include <string>
#include <cstddef>



namespace protocol
{
	namespace {
		std::string readStringField(
			const nlohmann::json& object,
			const char* field
		)
		{
			const auto& value = object.at(field);

			if (!value.is_string()) {
				throw DeserializationError(
					std::string("Field '") + field +
					"' must be a string"
				);
			}

			return value.get<std::string>();
		}



		template <typename T>
		T readUnsignedField(
			const nlohmann::json& object,
			const char* field
		)
		{
			const auto& value = object.at(field);

			if (!value.is_number_unsigned()) {
				throw DeserializationError(
					std::string("Field '") + field +
					"' must be an unsigned integer"
				);
			}

			const std::uint64_t raw = value.get<std::uint64_t>();

			if (raw > std::numeric_limits<T>::max()) {
				throw DeserializationError(
					std::string("Field '") + field +
					"' is out of range"
				);
			}

			return static_cast<T>(raw);
		}
	}


		
	std::string serializeMessage(const Message& message) {
		using json = nlohmann::json;

		json data;

		data["version"] = message.version;
		data["message_id"] = message.message_id;
		data["timestamp"] = message.timestamp;
		data["type"] = message.type;
		data["sender"] = message.sender;
		data["recipient"] = message.recipient;
		data["text"] = message.text;

		return data.dump();
	}



	Message deserializeMessage(const std::string& jsonText)
	{
		constexpr std::size_t MAX_JSON_SIZE = 1024 * 1024;

		if (jsonText.size() > MAX_JSON_SIZE)
			throw DeserializationError("JSON is too large");

		try {
			using json = nlohmann::json;

			const json data = json::parse(jsonText);

			if (!data.is_object())
				throw DeserializationError("JSON root must be an object");
			
			Message message;
			
			message.version =
				readUnsignedField<std::uint32_t>(data, "version");

			message.message_id =
				readUnsignedField<std::uint64_t>(data, "message_id");

			message.timestamp =
				readUnsignedField<std::uint64_t>(data, "timestamp");

			message.type = readStringField(data, "type");
			message.sender = readStringField(data, "sender");
			message.recipient = readStringField(data, "recipient");
			message.text = readStringField(data, "text");

			if (message.version != 1)
				throw DeserializationError("Unsupported protocol version");

			if (message.type != "chat.message")
				throw DeserializationError("Unsupported message type");

			if (message.sender.empty() ||
					message.recipient.empty() ||
					message.text.empty())
			{
				throw DeserializationError("Required message fields are empty");
			}

			return message;
		}
		catch (const nlohmann::json::exception& error) {
			throw DeserializationError(std::string("Invalid JSON message: ") + error.what());
		}
	}
}