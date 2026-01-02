cmake_minimum_required(VERSION 3.10)
include_directories(${CMAKE_SOURCE_DIR}/ground/include)
# 地面端可执行文件
add_executable(ground_system
    src/main.cpp
    src/DataProcessor.cpp
    src/Display.cpp
)

target_include_directories(ground_system PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/common/include
)

target_link_libraries(ground_system
    common_lib
)

