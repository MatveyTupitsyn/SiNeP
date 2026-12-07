#include <iostream>
#include <nlohmann/json.hpp>

using nm_json = nlohmann::json;





int main()
{
	nm_json user;

	nm_json message = {
		{"message_id", 34},
		{"timestamp", 67692281488},
		{"version", 1},
		{"type", "text"},
		{"sender", "Ruslan"},
		{"recipient", "Vagin"},
		{"text", "HELLOOOOOOOO!!!"}
	};

	std::cout << message.dump(2);

	return 0;
}