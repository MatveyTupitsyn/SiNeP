#include <iostream>

#include "protocol/message.hpp"
#include "protocol/message_serializer.hpp"



void testDeserialization(const std::string& input) {
	try {
		auto message = protocol::deserializeMessage(input);

		std::cout << "approved!\n";
	}
	catch (const protocol::DeserializationError& error) {
		std::cout << "Message rejected: " << error.what() << '\n';
	}
}



bool sameMessage(
	const protocol::Message& first,
	const protocol::Message& second
) 
{
	return 
		first.version == second.version &&
		first.message_id == second.message_id &&
		first.timestamp == second.timestamp &&
		first.type == second.type &&
		first.sender == second.sender &&
		first.recipient == second.recipient &&
		first.text == second.text;
}



int main()
{
	protocol::Message message;

	message.message_id = 42;
	message.timestamp = 500000;

	message.sender = "ruslan";
	message.recipient = "alex";
	message.text = "killme";

	const auto jsonData = protocol::serializeMessage(message);

	try {
		const protocol::Message decoded =
			protocol::deserializeMessage(jsonData);

		std::cout << "Sender: " << decoded.sender << '\n';

		std::cout << "Recepient: " << decoded.recipient << '\n';

		std::cout << "Text: " << decoded.text << '\n';

		std::cout << std::boolalpha << sameMessage(message, decoded);
	}
	catch (const protocol::DeserializationError& error) {
		std::cerr << "Deserialization error: " << error.what() << '\n';
	}

	std::string input1 = "{\"version\": 1,\"message_id\" : 42,\"timestamp\" : 500000,\"type\" : \"chat.message\",\"sender\" : \"ruslan\",\"recipient\" : \"alex\",\"text\" : \"Привет!\"}";
	std::string input2 = "{\"sender\": \"ruslan\"";
	std::string input3 = "{\"version\": 1,\"message_id\" : 42,\"timestamp\" : 500000,\"type\" : \"chat.message\",\"sender\" : 12345,\"recipient\" : \"alex\",\"text\" : \"Привет!\"}";
	std::string input4 = "{\"version\": 1,\"message_id\" : 42,\"timestamp\" : 500000,\"type\" : \"chat.message\",\"sender\" : \"ruslan\",\"recipient\" : \"alex\"}";
	std::string input5 = "{\"version\": 2, \"message_id\" : 42, \"timestamp\" : 500000, \"type\" : \"chat.message\", \"sender\" : \"ruslan\", \"recipient\" : \"alex\", \"text\" : \"Привет!\"}";

	testDeserialization(input1);
	testDeserialization(input2);
	testDeserialization(input3);
	testDeserialization(input4);
	testDeserialization(input5);
	
	return 0;
}