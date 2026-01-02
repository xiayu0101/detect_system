cmake_minimum_required(VERSION 3.10)
project(DetectSystem VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include_directories(${CMAKE_SOURCE_DIR}/common/include)


# 公共库
add_subdirectory(common)

# 嵌入式端
add_subdirectory(embedded)

# 地面端
add_subdirectory(ground)

