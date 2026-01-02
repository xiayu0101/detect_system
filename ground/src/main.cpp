#include "ModuleFactory.h"
#include "Config.h"
#include "Communication.h"
#include "DataProcessor.h"
#include "Display.h"
#include "Logger.h"
#include <iostream>
#include <vector>
#include <memory>
#include <thread>
#include <chrono>
#ifdef _WIN32
#include <windows.h>
#else
#include <signal.h>
#endif

// 注册模块
REGISTER_MODULE(DataProcessor, "DataProcessor")
REGISTER_MODULE(Display, "Display")

class GroundSystem {
public:
    bool initialize(const std::string& configFile) {
        Config config;
        if (!config.loadFromFile(configFile)) {
            LOG_ERROR("无法加载配置文件: " << configFile);
            return false;
        }
        
        // 初始化通信
        std::string commConfig = config.getString("communication", "127.0.0.1:9999,127.0.0.1:8888");
        communication = std::make_unique<UdpCommunication>();
        if (!communication->initialize(commConfig)) {
            LOG_ERROR("通信初始化失败");
            return false;
        }
        
        // 设置接收回调
        communication->setReceiveCallback([this](const DataPacket& data) {
            receiveData(data);
        });
        
        // 加载模块配置
        std::vector<std::string> moduleTypes = config.getArray("modules");
        if (moduleTypes.empty()) {
            LOG_ERROR("未配置模块");
            return false;
        }
        
        // 创建模块
        for (const auto& type : moduleTypes) {
            auto module = ModuleFactory::getInstance().createModule(type);
            if (!module) {
                LOG_WARN("无法创建模块: " << type);
                continue;
            }
            
            // 获取模块配置
            std::string moduleConfig = config.getString(type + "_config", "");
            if (!module->initialize(moduleConfig)) {
                LOG_ERROR("模块初始化失败: " << type);
                continue;
            }
            
            modules.push_back(std::move(module));
            LOG_INFO("模块加载成功: " << type);
        }
        
        if (modules.empty()) {
            LOG_ERROR("没有成功加载任何模块");
            return false;
        }
        
        running = true;
        return true;
    }
    
    void receiveData(const DataPacket& data) {
        // 处理接收到的数据
        DataPacket input = data;
        DataPacket output;
        
        // 通过模块流水线处理
        for (auto& module : modules) {
            if (module->process(input, output)) {
                input = output;
            } else {
                break;
            }
        }
    }
    
    void run() {
        LOG_INFO("地面端系统启动...");
        LOG_INFO("等待接收数据...");
        
        while (running) {
            DataPacket data;
            if (communication->receive(data, 100)) {
                receiveData(data);
            }
#ifdef _WIN32
            Sleep(10);
#else
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
#endif
        }
    }

    void stop() {
            // 修复：添加缺少的命名空间
            // 修复: 添加 #include <thread> 以及 #include <chrono> 到文件头部（确保已加）
        running = false;
        if (modules.size() > 0) {
            // 显示统计信息
            auto* display = dynamic_cast<Display*>(modules.back().get());
            if (display) {
                display->showStatistics();
            }
        }
    }
    
private:
    std::vector<std::unique_ptr<Module>> modules;
    std::unique_ptr<Communication> communication;
    bool running = false;
};

static GroundSystem* g_system = nullptr;

#ifndef _WIN32
void signalHandler(int signal) {
    if (g_system) {
        LOG_INFO("\n接收到停止信号，正在关闭...");
        g_system->stop();
    }
    exit(0);
}
#endif

int main(int argc, char* argv[]) {
    // 初始化Logger
    std::string logFile = "ground_system.log";
    Logger::getInstance().initialize(logFile, LogLevel::INFO, true);
    LOG_INFO("=== 地面端系统启动 ===");
    
    std::string configFile = "ground_config.txt";
    if (argc > 1) {
        configFile = argv[1];
    }
    
    GroundSystem system;
    g_system = &system;
    
    // 注册信号处理
#ifdef _WIN32
    SetConsoleCtrlHandler([](DWORD dwCtrlType) -> BOOL {
        if (g_system) {
            LOG_INFO("\n接收到停止信号，正在关闭...");
            g_system->stop();
        }
        return TRUE;
    }, TRUE);
#else
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);
#endif
    
    if (!system.initialize(configFile)) {
        LOG_ERROR("系统初始化失败");
        return 1;
    }
    
    // 运行系统
    system.run();
    
    LOG_INFO("=== 地面端系统关闭 ===");
    Logger::getInstance().cleanup();
    return 0;
}

