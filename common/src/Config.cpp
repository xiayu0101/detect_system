#include "Config.h"
#include <algorithm>
#include <cctype>

bool Config::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "无法打开配置文件: " << filename << std::endl;
        return false;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        parseLine(line);
    }
    
    file.close();
    return true;
}

bool Config::loadFromString(const std::string& configStr) {
    // 检查是否包含换行符，如果有则按行解析
    if (configStr.find('\n') != std::string::npos) {
        std::istringstream stream(configStr);
        std::string line;
        while (std::getline(stream, line)) {
            parseLine(line);
        }
    } else {
        // 单行格式，可能是逗号分隔的key=value对
        std::string trimmed = trim(configStr);
        if (!trimmed.empty()) {
            // 尝试按逗号分割
            std::istringstream stream(trimmed);
            std::string item;
            while (std::getline(stream, item, ',')) {
                parseLine(item);
            }
        }
    }
    return true;
}

void Config::parseLine(const std::string& line) {
    std::string trimmed = trim(line);
    
    // 跳过空行和注释
    if (trimmed.empty() || trimmed[0] == '#' || trimmed[0] == ';') {
        return;
    }
    
    // 解析 key=value 格式
    size_t pos = trimmed.find('=');
    if (pos != std::string::npos) {
        std::string key = trim(trimmed.substr(0, pos));
        std::string value = trim(trimmed.substr(pos + 1));
        configMap[key] = value;
    }
}

std::string Config::getString(const std::string& key, const std::string& defaultValue) const {
    auto it = configMap.find(key);
    if (it != configMap.end()) {
        return it->second;
    }
    return defaultValue;
}

int Config::getInt(const std::string& key, int defaultValue) const {
    auto it = configMap.find(key);
    if (it != configMap.end()) {
        try {
            return std::stoi(it->second);
        } catch (...) {
            return defaultValue;
        }
    }
    return defaultValue;
}

double Config::getDouble(const std::string& key, double defaultValue) const {
    auto it = configMap.find(key);
    if (it != configMap.end()) {
        try {
            return std::stod(it->second);
        } catch (...) {
            return defaultValue;
        }
    }
    return defaultValue;
}

bool Config::getBool(const std::string& key, bool defaultValue) const {
    auto it = configMap.find(key);
    if (it != configMap.end()) {
        std::string value = it->second;
        std::transform(value.begin(), value.end(), value.begin(), ::tolower);
        return (value == "true" || value == "1" || value == "yes");
    }
    return defaultValue;
}

std::vector<std::string> Config::getArray(const std::string& key) const {
    std::vector<std::string> result;
    auto it = configMap.find(key);
    if (it != configMap.end()) {
        std::istringstream stream(it->second);
        std::string item;
        while (std::getline(stream, item, ',')) {
            std::string trimmed = trim(item);
            if (!trimmed.empty()) {
                result.push_back(trimmed);
            }
        }
    }
    return result;
}

bool Config::hasKey(const std::string& key) const {
    return configMap.find(key) != configMap.end();
}

void Config::setValue(const std::string& key, const std::string& value) {
    configMap[key] = value;
}

std::vector<std::string> Config::getAllKeys() const {
    std::vector<std::string> keys;
    for (const auto& pair : configMap) {
        keys.push_back(pair.first);
    }
    return keys;
}

void Config::clear() {
    configMap.clear();
}

std::string Config::trim(const std::string& str) const {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

