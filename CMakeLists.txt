cmake_minimum_required(VERSION 3.14...4.0)
project(test LANGUAGES CXX)
include(FetchContent)




set(JSON_BuildTests OFF CACHE INTERNAL "")
set(JSON_Install OFF CACHE INTERNAL "")

FetchContent_Declare(nlohmann_json
	URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
FetchContent_MakeAvailable(nlohmann_json)




add_executable(test
	src/protocol/protocol_demo.cpp
)

target_link_libraries(test PRIVATE
	nlohmann_json::nlohmann_json
)

target_compile_features(test PRIVATE
	cxx_std_17
)

