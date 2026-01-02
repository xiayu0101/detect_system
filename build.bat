@echo off
REM Windows构建脚本

echo 正在创建构建目录...
if not exist build mkdir build
cd build

echo 正在生成CMake文件...
cmake ..

if %ERRORLEVEL% NEQ 0 (
    echo CMake生成失败！
    pause
    exit /b 1
)

echo 正在编译项目...
cmake --build . --config Release

if %ERRORLEVEL% NEQ 0 (
    echo 编译失败！
    pause
    exit /b 1
)

echo.
echo 编译成功！
echo 可执行文件位置：
echo   - embedded_system: build\embedded\Release\embedded_system.exe
echo   - ground_system: build\ground\Release\ground_system.exe
echo.
pause

