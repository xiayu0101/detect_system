# 检测系统

一个基于C++的简易部署、运行快速的检测系统，采用工厂模式和插件式框架设计。

## 系统架构

系统包含两个部分：
- **嵌入式端**：负责接收数据，进行初步的检测处理
- **地面端**：负责进一步的数据处理和显示

## 设计特点

1. **工厂模式**：每个功能模块抽象为一个类，通过工厂模式统一创建
2. **插件式框架**：采用配置方式将多个功能模块连接，保障功能模块配置的灵活性
3. **模块化设计**：所有模块继承自`Module`基类，实现统一的接口

## 项目结构

```
detect_system/
├── common/              # 公共代码库
│   ├── include/        # 头文件
│   │   ├── Module.h           # 模块基类
│   │   ├── ModuleFactory.h    # 工厂类
│   │   ├── Config.h           # 配置管理
│   │   ├── Communication.h    # 通信接口
│   │   └── DataTypes.h        # 数据类型定义
│   └── src/            # 源文件
├── embedded/           # 嵌入式端
│   ├── include/        # 头文件
│   │   ├── DataReceiver.h     # 数据接收模块
│   │   └── PreDetection.h     # 初步检测模块
│   └── src/           # 源文件
├── ground/             # 地面端
│   ├── include/        # 头文件
│   │   ├── DataProcessor.h     # 数据处理模块
│   │   └── Display.h          # 显示模块
│   └── src/           # 源文件
├── embedded_config.txt # 嵌入式端配置文件
├── ground_config.txt   # 地面端配置文件
└── CMakeLists.txt      # 主CMake文件
```

## 编译方法

### 前置要求
- CMake 3.10 或更高版本
- C++17 兼容的编译器（GCC 7+, Clang 5+, MSVC 2017+）

### 快速编译（推荐）

**Windows:**
```bash
build.bat
```

**Linux/Mac:**
```bash
chmod +x build.sh
./build.sh
```

### 手动编译步骤

```bash
# 创建构建目录
mkdir build
cd build

# 生成构建文件
cmake ..

# 编译
cmake --build .

# Windows上使用
cmake --build . --config Release
```

### 编译输出

**Windows:**
- `build\embedded\Release\embedded_system.exe` - 嵌入式端可执行文件
- `build\ground\Release\ground_system.exe` - 地面端可执行文件

**Linux/Mac:**
- `build/embedded/embedded_system` - 嵌入式端可执行文件
- `build/ground/ground_system` - 地面端可执行文件

## 运行方法

### 1. 启动地面端（先启动）

```bash
# Linux/Mac
cd build/ground
./ground_system [配置文件路径]

# Windows
cd build\ground\Release
ground_system.exe [配置文件路径]
```

默认使用 `ground_config.txt` 作为配置文件（需要将配置文件复制到可执行文件目录，或使用绝对路径）。

### 2. 启动嵌入式端

```bash
# Linux/Mac
cd build/embedded
./embedded_system [配置文件路径]

# Windows
cd build\embedded\Release
embedded_system.exe [配置文件路径]
```

默认使用 `embedded_config.txt` 作为配置文件（需要将配置文件复制到可执行文件目录，或使用绝对路径）。

**提示：** 可以将配置文件复制到可执行文件所在目录，或使用绝对路径指定配置文件位置。

## 配置文件说明

### 嵌入式端配置 (embedded_config.txt)

```ini
# 通信配置
communication=127.0.0.1:8888,127.0.0.1:9999

# 模块列表（按处理顺序）
modules=DataReceiver,PreDetection

# 各模块的配置参数
DataReceiver_config=data_size=1024
DataReceiver_config=sample_rate=10

PreDetection_config=threshold=0.5
PreDetection_config=min_object_size=10
PreDetection_config=enable_filtering=true
```

### 地面端配置 (ground_config.txt)

```ini
# 通信配置
communication=127.0.0.1:9999,127.0.0.1:8888

# 模块列表（按处理顺序）
modules=DataProcessor,Display

# 各模块的配置参数
DataProcessor_config=noise_reduction=true
DataProcessor_config=enhancement=true
DataProcessor_config=processing_level=2

Display_config=visualization=true
Display_config=display_interval=10
```

## 模块开发指南

### 创建新模块

1. **定义模块类**（继承自`Module`基类）：

```cpp
#include "../common/include/Module.h"

class MyModule : public Module {
public:
    MyModule();
    bool initialize(const std::string& config) override;
    bool process(const DataPacket& input, DataPacket& output) override;
    std::string getName() const override { return moduleName; }
    std::string getType() const override { return moduleType; }
};
```

2. **实现模块功能**

3. **注册模块**（在main.cpp中）：

```cpp
REGISTER_MODULE(MyModule, "MyModule")
```

4. **在配置文件中添加模块**：

```ini
modules=DataReceiver,PreDetection,MyModule
MyModule_config=param1=value1
```

## 系统特点

- ✅ **快速部署**：简单的CMake构建系统，一键编译
- ✅ **灵活配置**：通过配置文件动态组合模块
- ✅ **插件式架构**：易于扩展新功能模块
- ✅ **工厂模式**：统一的模块创建和管理
- ✅ **跨平台**：支持Windows、Linux、MacOS

## 注意事项

1. 确保嵌入式端和地面端的通信端口配置正确且不冲突
2. 模块处理顺序由配置文件中的`modules`列表决定
3. 各模块的配置参数通过`模块名_config`格式指定
4. 系统使用UDP通信，确保网络配置正确

## 许可证

本项目采用MIT许可证。

