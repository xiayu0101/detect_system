cmake_minimum_required(VERSION 3.10)
include_directories(${CMAKE_SOURCE_DIR}/embedded/include)
# 嵌入式端可执行文件
add_executable(embedded_system
    src/main.cpp
    src/DataReceiver.cpp
    src/PreDetection.cpp
)

target_include_directories(embedded_system PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/common/include
)

target_link_libraries(embedded_system
    common_lib
)

# 链接线程库以支持 std::thread (跨平台)
find_package(Threads REQUIRED)
target_link_libraries(embedded_system Threads::Threads)

# 在 MinGW 上需要额外的编译标志
if(MINGW)
    target_compile_options(embedded_system PRIVATE -pthread)
    target_link_options(embedded_system PRIVATE -pthread)
endif()

