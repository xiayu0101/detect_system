#!/bin/bash
# Linux/Mac构建脚本

echo "正在创建构建目录..."
mkdir -p build
cd build

echo "正在生成CMake文件..."
cmake ..

if [ $? -ne 0 ]; then
    echo "CMake生成失败！"
    exit 1
fi

echo "正在编译项目..."
cmake --build .

if [ $? -ne 0 ]; then
    echo "编译失败！"
    exit 1
fi

echo ""
echo "编译成功！"
echo "可执行文件位置："
echo "  - embedded_system: build/embedded/embedded_system"
echo "  - ground_system: build/ground/ground_system"
echo ""

