cmake_minimum_required(VERSION 3.28)
project(protocol_demo LANGUAGES CXX)



# ============================================================================
# Внешние зависимости
# ============================================================================

include(FetchContent)

set(JSON_BuildTests OFF CACHE INTERNAL "")
set(JSON_Install OFF CACHE INTERNAL "")

FetchContent_Declare(nlohmann_json
	URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
FetchContent_MakeAvailable(nlohmann_json)



# ============================================================================
# Зависимости Qt
# ============================================================================

find_package(Qt6 6.12...<6.13 REQUIRED COMPONENTS
	Core
	Network
)



# ============================================================================
# Messenger Protocol
# ============================================================================

add_library(messenger_protocol
	src/protocol/message_serializer.cpp
	src/protocol/frame_codec.cpp
)

target_include_directories(messenger_protocol PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(messenger_protocol PRIVATE
	nlohmann_json::nlohmann_json
)

target_compile_features(messenger_protocol PUBLIC
	cxx_std_20
)



# ============================================================================
# Messenger Demo
# ============================================================================

add_executable(protocol_demo
	src/protocol/protocol_demo.cpp
)

target_link_libraries(protocol_demo PRIVATE
	messenger_protocol
)



# ============================================================================
# Qt Network Smoke Test
# ============================================================================

add_executable(qt_network_smoke
	tools/qt_network_smoke.cpp
)

target_link_libraries(qt_network_smoke PRIVATE
	Qt6::Core
	Qt6::Network
)

target_compile_features(qt_network_smoke PRIVATE
	cxx_std_20
)