#include "PreDetection.h"
#include "Config.h"
#include <iostream>
#include <algorithm>
#include <cmath>

PreDetection::PreDetection() 
    : detectionThreshold(0.5f), minObjectSize(10), enableFiltering(true) {
    moduleName = "PreDetection";
    moduleType = "PreDetection";
}

bool PreDetection::initialize(const std::string& config) {
    Config cfg;
    if (!config.empty()) {
        cfg.loadFromString(config);
        detectionThreshold = static_cast<float>(cfg.getDouble("threshold", 0.5));
        minObjectSize = cfg.getInt("min_object_size", 10);
        enableFiltering = cfg.getBool("enable_filtering", true);
    }
    
    std::cout << "[PreDetection] 初始化完成 - 阈值: " << detectionThreshold 
              << ", 最小对象大小: " << minObjectSize << std::endl;
    return true;
}

bool PreDetection::process(const DataPacket& input, DataPacket& output) {
    if (!input.isValid) {
        return false;
    }
    
    output = input;
    
    // 执行初步检测
    if (performDetection(input, output)) {
        // 添加检测结果到数据包
        // 这里简化处理，实际应该序列化检测结果
        output.isValid = true;
        return true;
    }
    
    return false;
}

bool PreDetection::performDetection(const DataPacket& input, DataPacket& output) {
    // 简化的检测算法：计算数据统计特征
    if (input.data.empty()) {
        return false;
    }
    
    // 计算平均值和方差
    double sum = 0.0;
    for (uint8_t val : input.data) {
        sum += val;
    }
    double mean = sum / input.data.size();
    
    double variance = 0.0;
    for (uint8_t val : input.data) {
        variance += (val - mean) * (val - mean);
    }
    variance /= input.data.size();
    double stdDev = std::sqrt(variance);
    
    // 简单的阈值检测
    double normalizedStdDev = stdDev / 255.0;
    bool detected = normalizedStdDev > detectionThreshold;
    
    if (detected) {
        // 在输出数据中添加检测标记
        output.data.insert(output.data.end(), 
                          reinterpret_cast<const uint8_t*>(&detected), 
                          reinterpret_cast<const uint8_t*>(&detected) + sizeof(bool));
    }
    
    return detected;
}

