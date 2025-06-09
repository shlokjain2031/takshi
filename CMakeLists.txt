cmake_minimum_required(VERSION 3.30)
project(takshi)

set(CMAKE_CXX_STANDARD 20)

set(CMAKE_TOOLCHAIN_FILE "/Users/shlokjain/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")

# Find libwebsockets via pkg-config
find_package(PkgConfig REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(libuv REQUIRED)
find_package(ZLIB REQUIRED)
pkg_check_modules(LWS REQUIRED libwebsockets)

# Include directories
include_directories(
        ${LWS_INCLUDE_DIRS}
        ${CMAKE_SOURCE_DIR}/include
)
link_directories(${LWS_LIBRARY_DIRS})

add_executable(takshi src/main.cpp
        src/config.cpp
        src/sbe_parser.cpp
        src/web_socket.cpp
        include/config.h
        include/sbe_parser.h
        include/web_socket.h)

# Link libraries
target_link_libraries(
        takshi
        ${LWS_LIBRARIES}
        OpenSSL::SSL
        OpenSSL::Crypto
        uv
        ZLIB::ZLIB
)