cmake_minimum_required(VERSION 3.10)
project(SmartInventory)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(SmartInventory
    src/main.cpp
    src/Product.cpp
    src/Inventory.cpp
    src/Sale.cpp
)

# Crow requires threading
find_package(Threads REQUIRED)
target_link_libraries(SmartInventory PRIVATE Threads::Threads)
