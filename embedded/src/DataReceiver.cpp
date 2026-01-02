#include "DataReceiver.h"
#include "Config.h"
#include <chrono>
#include <iostream>
#include <random>

DataReceiver::DataReceiver() 
    : sequenceCounter(0), randomGen(std::random_device{}()), 
      dataSize(1024), sampleRate(10) {
    moduleName = "DataReceiver";
    moduleType = "DataReceiver";
}

bool DataReceiver::initialize(const std::string& config) {
    Config cfg;
    if (!config.empty()) {
        cfg.loadFromString(config);
        dataSize = cfg.getInt("data_size", 1024);
        sampleRate = cfg.getInt("sample_rate", 10);
    }
    
    std::cout << "[DataReceiver] 初始化完成 - 数据大小: " << dataSize 
              << ", 采样率: " << sampleRate << " Hz" << std::endl;
    return true;
}

bool DataReceiver::process(const DataPacket& input, DataPacket& output) {
    // 生成模拟数据
    auto now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    
    output.timestamp = now;
    output.sequence = sequenceCounter++;
    output.source = "sensor";
    output.data.resize(dataSize);
    
    // 填充随机数据（模拟传感器数据）
    std::uniform_int_distribution<uint8_t> dist(0, 255);
    for (size_t i = 0; i < output.data.size(); ++i) {
        output.data[i] = dist(randomGen);
    }
    
    output.isValid = true;
    return true;
}

