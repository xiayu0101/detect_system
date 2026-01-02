#include "Display.h"
#include "Config.h"
#include <iostream>
#include <iomanip>
#include <ctime>

Display::Display() 
    : enableVisualization(true), displayInterval(10), 
      frameCount(0), detectionCount(0) {
    moduleName = "Display";
    moduleType = "Display";
}

bool Display::initialize(const std::string& config) {
    Config cfg;
    if (!config.empty()) {
        cfg.loadFromString(config);
        enableVisualization = cfg.getBool("visualization", true);
        displayInterval = cfg.getInt("display_interval", 10);
    }
    
    std::cout << "[Display] 初始化完成 - 可视化: " << enableVisualization 
              << ", 显示间隔: " << displayInterval << std::endl;
    return true;
}

bool Display::process(const DataPacket& input, DataPacket& output) {
    if (!input.isValid) {
        return false;
    }
    
    output = input;
    frameCount++;
    
    // 检查是否有检测结果（简化判断）
    if (input.data.size() > 0) {
        detectionCount++;
    }
    
    // 定期显示信息
    if (enableVisualization && frameCount % displayInterval == 0) {
        printFrameInfo(input);
    }
    
    return true;
}

void Display::printFrameInfo(const DataPacket& data) {
    std::cout << "\n========== 帧信息 ==========" << std::endl;
    std::cout << "时间戳: " << data.timestamp << std::endl;
    std::cout << "序列号: " << data.sequence << std::endl;
    std::cout << "数据源: " << data.source << std::endl;
    std::cout << "数据大小: " << data.data.size() << " 字节" << std::endl;
    std::cout << "有效性: " << (data.isValid ? "是" : "否") << std::endl;
    
    // 显示数据统计
    if (!data.data.empty()) {
        int sum = 0;
        uint8_t minVal = 255, maxVal = 0;
        for (uint8_t val : data.data) {
            sum += val;
            minVal = std::min(minVal, val);
            maxVal = std::max(maxVal, val);
        }
        double avg = static_cast<double>(sum) / data.data.size();
        
        std::cout << "数据统计 - 最小值: " << static_cast<int>(minVal) 
                  << ", 最大值: " << static_cast<int>(maxVal)
                  << ", 平均值: " << std::fixed << std::setprecision(2) << avg << std::endl;
    }
    
    std::cout << "===========================" << std::endl;
}

void Display::showStatistics() const {
    std::cout << "\n========== 统计信息 ==========" << std::endl;
    std::cout << "总帧数: " << frameCount << std::endl;
    std::cout << "检测次数: " << detectionCount << std::endl;
    if (frameCount > 0) {
        double detectionRate = (static_cast<double>(detectionCount) / frameCount) * 100.0;
        std::cout << "检测率: " << std::fixed << std::setprecision(2) 
                  << detectionRate << "%" << std::endl;
    }
    std::cout << "=============================" << std::endl;
}

