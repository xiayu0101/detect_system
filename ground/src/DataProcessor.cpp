#include "DataProcessor.h"
#include "Config.h"
#include <iostream>
#include <algorithm>
#include <numeric>

DataProcessor::DataProcessor() 
    : enableNoiseReduction(true), enableEnhancement(true), processingLevel(2) {
    moduleName = "DataProcessor";
    moduleType = "DataProcessor";
}

bool DataProcessor::initialize(const std::string& config) {
    Config cfg;
    if (!config.empty()) {
        cfg.loadFromString(config);
        enableNoiseReduction = cfg.getBool("noise_reduction", true);
        enableEnhancement = cfg.getBool("enhancement", true);
        processingLevel = cfg.getInt("processing_level", 2);
    }
    
    std::cout << "[DataProcessor] 初始化完成 - 降噪: " << enableNoiseReduction 
              << ", 增强: " << enableEnhancement << std::endl;
    return true;
}

bool DataProcessor::process(const DataPacket& input, DataPacket& output) {
    if (!input.isValid) {
        return false;
    }
    
    output = input;
    
    // 应用降噪
    if (enableNoiseReduction) {
        applyNoiseReduction(output);
    }
    
    // 应用增强
    if (enableEnhancement) {
        applyEnhancement(output);
    }
    
    return true;
}

void DataProcessor::applyNoiseReduction(DataPacket& data) {
    if (data.data.size() < 3) {
        return;
    }
    
    // 简单的移动平均滤波
    std::vector<uint8_t> filtered(data.data.size());
    filtered[0] = data.data[0];
    filtered[data.data.size() - 1] = data.data[data.data.size() - 1];
    
    for (size_t i = 1; i < data.data.size() - 1; ++i) {
        int sum = data.data[i - 1] + data.data[i] + data.data[i + 1];
        filtered[i] = static_cast<uint8_t>(sum / 3);
    }
    
    data.data = filtered;
}

void DataProcessor::applyEnhancement(DataPacket& data) {
    if (data.data.empty()) {
        return;
    }
    
    // 计算直方图均衡化
    std::vector<int> histogram(256, 0);
    for (uint8_t val : data.data) {
        histogram[val]++;
    }
    
    // 累积分布
    std::vector<int> cdf(256, 0);
    cdf[0] = histogram[0];
    for (int i = 1; i < 256; ++i) {
        cdf[i] = cdf[i - 1] + histogram[i];
    }
    
    // 归一化并应用
    int total = static_cast<int>(data.data.size());
    if (total > 0) {
        for (size_t i = 0; i < data.data.size(); ++i) {
            int normalized = (cdf[data.data[i]] * 255) / total;
            data.data[i] = static_cast<uint8_t>(std::min(255, std::max(0, normalized)));
        }
    }
}

