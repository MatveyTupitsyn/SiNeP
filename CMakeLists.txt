cmake_minimum_required(VERSION 3.14...4.0)
project(protocol_demo LANGUAGES CXX)
include(FetchContent)




set(JSON_BuildTests OFF CACHE INTERNAL "")
set(JSON_Install OFF CACHE INTERNAL "")

FetchContent_Declare(nlohmann_json
	URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
FetchContent_MakeAvailable(nlohmann_json)




add_library(messenger_protocol
	src/protocol/message_serializer.cpp
)

target_include_directories(messenger_protocol PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(messenger_protocol PRIVATE
	nlohmann_json::nlohmann_json
)

add_executable(protocol_demo
	src/protocol/protocol_demo.cpp
)

target_link_libraries(protocol_demo PRIVATE
	messenger_protocol
)

target_include_directories(protocol_demo PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(protocol_demo PRIVATE
	cxx_std_17
)

