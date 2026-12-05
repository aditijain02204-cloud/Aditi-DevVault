cmake_minimum_required(VERSION 3.28)

project(CyberSentinel LANGUAGES CXX)

include(FetchContent)

# Download SFML 3.1
FetchContent_Declare(
    SFML
    URL https://github.com/SFML/SFML/archive/refs/tags/3.1.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(SFML)

# Create application
add_executable(CyberSentinel
    CyberSentinel.cpp
    CyberSentinel.h
)

# C++ standard
target_compile_features(CyberSentinel PRIVATE cxx_std_17)

# Link graphics library
target_link_libraries(CyberSentinel PRIVATE SFML::Graphics)