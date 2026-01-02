#include "ModuleFactory.h"
#include "Config.h"
#include "Communication.h"
#include "DataReceiver.h"
#include "PreDetection.h"
#include "Logger.h"
#include <iostream>
#include <vector>
#include <memory>
#include <chrono>
#ifdef _WIN32
#include <windows.h>
#else
#include <thread>
#endif

// 注册模块
REGISTER_MODULE(DataReceiver, "DataReceiver")
REGISTER_MODULE(PreDetection, "PreDetection")

class EmbeddedSystem {
public:
    bool initialize(const std::string& configFile) {
        Config config;
        if (!config.loadFromFile(configFile)) {
            LOG_ERROR("无法加载配置文件: " << configFile);
            return false;
        }
        
        // 初始化通信
        std::string commConfig = config.getString("communication", "127.0.0.1:8888,127.0.0.1:9999");
        communication = std::make_unique<UdpCommunication>();
        if (!communication->initialize(commConfig)) {
            LOG_ERROR("通信初始化失败");
            return false;
        }
        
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
    
    void run() {
        LOG_INFO("嵌入式系统启动...");
        
        DataPacket currentData;
        uint32_t frameCount = 0;
        
        while (running) {
            // 处理数据流水线
            DataPacket input;
            DataPacket output;
            
            // 第一个模块生成数据
            if (modules.size() > 0 && modules[0]->process(input, output)) {
                currentData = output;
                
                // 后续模块依次处理
                for (size_t i = 1; i < modules.size(); ++i) {
                    input = currentData;
                    if (modules[i]->process(input, output)) {
                        currentData = output;
                    } else {
                        break;
                    }
                }
                
                // 发送处理后的数据到地面端
                if (currentData.isValid) {
                    communication->send(currentData);
                    frameCount++;
                    
                    if (frameCount % 100 == 0) {
                        LOG_INFO("已处理 " << frameCount << " 帧数据");
                    }
                }
            }
            // 控制处理频率
#ifdef _WIN32
            Sleep(100);
#else
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
#endif
        }
    }
    
    void stop() {
        running = false;
    }
    
private:
    std::vector<std::unique_ptr<Module>> modules;
    std::unique_ptr<Communication> communication;
    bool running = false;
};

int main(int argc, char* argv[]) {
    // 初始化Logger
    std::string logFile = "embedded_system.log";
    Logger::getInstance().initialize(logFile, LogLevel::INFO, true);
    LOG_INFO("=== 嵌入式系统启动 ===");
    
    std::string configFile = "embedded_config.txt";
    if (argc > 1) {
        configFile = argv[1];
    }
    
    EmbeddedSystem system;
    if (!system.initialize(configFile)) {
        LOG_ERROR("系统初始化失败");
        return 1;
    }
    
    // 运行系统
    system.run();
    
    LOG_INFO("=== 嵌入式系统关闭 ===");
    Logger::getInstance().cleanup();
    return 0;
}

