cmake_minimum_required(VERSION 3.20)
project(grpc_health_minimal CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# Fetch gRPC + its dependencies (abseil, protobuf, etc.)
set(ABSL_PROPAGATE_CXX_STD ON)
FetchContent_Declare(
  grpc
  GIT_REPOSITORY https://github.com/grpc/grpc.git
  GIT_TAG        v1.62.0 # or newer
)
set(FETCHCONTENT_QUIET OFF)
FetchContent_MakeAvailable(grpc)

add_executable(health_server src/main.cpp)

# Prefer static to make containerization easier for a demo
set_target_properties(health_server PROPERTIES
  POSITION_INDEPENDENT_CODE ON
)

target_link_libraries(health_server
  PRIVATE
    gRPC::grpc++               # core gRPC C++
    gRPC::grpc++_reflection    # optional; harmless even if unused
)

# Speed up local builds a bit
if (MSVC)
  target_compile_options(health_server PRIVATE /W4 /O2)
else()
  target_compile_options(health_server PRIVATE -Wall -Wextra -Wpedantic -O2)
endif()
