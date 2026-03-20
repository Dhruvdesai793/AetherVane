cmake_minimum_required(VERSION 3.10)
project(AetherVane)

# 1. Use C++ 17 for modern features
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 2. Tell the compiler where the paru-installed headers are
# The AUR package puts them in this specific folder
include_directories(/usr/include/pcapplusplus)

# 3. Create the executable from your main.cpp
add_executable(aether_vane main.cpp)

# 4. Link the libraries in the correct order (order matters in C++!)
# We link the 3 PcapPlusPlus libs + the system's pcap lib
target_link_libraries(aether_vane 
    Pcap++ 
    Packet++ 
    Common++ 
    pcap 
    pthread
)