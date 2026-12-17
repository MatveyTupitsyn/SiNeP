#include <iostream>

#include "protocol/message.hpp"
#include "protocol/message_serializer.hpp"
#include "protocol/frame_codec.hpp"


int main()
{
	std::string payload = "hello";
	auto frame = protocol::encodeFrame(payload);

	std::cout << "payload size: " << payload.size() << '\n';
	std::cout << "frame size: "   << frame.size()   << '\n';

	payload = "привет!";
	frame = protocol::encodeFrame(payload);

	std::cout << "payload size: " << payload.size() << '\n';
	std::cout << "frame size: " << frame.size() << '\n';


	payload = "んにちは";
	frame = protocol::encodeFrame(payload);

	std::cout << "payload size: " << payload.size() << '\n';
	std::cout << "frame size: " << frame.size() << '\n';

	
	protocol::Message message;
	message.sender = "rarara";
	message.recipient = "rarara";
	message.text = "testing";
	std::string jsonData = protocol::serializeMessage(message);
	std::vector<std::uint8_t> messageFrame = protocol::encodeFrame(jsonData);

	for (size_t i = 0; i < 40; i++)
	{
		std::cout << messageFrame[i];
	}

	bool s = messageFrame.size() == jsonData.size() + 4;

	std::cout << '\n' << s;

	return 0;
}