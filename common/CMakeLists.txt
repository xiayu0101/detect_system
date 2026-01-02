cmake_minimum_required(VERSION 3.10)

# 公共库
add_library(common_lib STATIC
    src/ModuleFactory.cpp
    src/Config.cpp
    src/Communication.cpp
    src/Logger.cpp
)

target_include_directories(common_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Windows平台链接库
if(WIN32)
    target_link_libraries(common_lib ws2_32)
endif()

