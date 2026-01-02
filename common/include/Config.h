#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <map>
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>

/**
 * @brief 配置管理类 - 解析和管理配置文件
 */
class Config {
public:
    /**
     * @brief 加载配置文件
     * @param filename 配置文件路径
     * @return 是否加载成功
     */
    bool loadFromFile(const std::string& filename);
    
    /**
     * @brief 从字符串加载配置
     * @param configStr 配置字符串
     * @return 是否加载成功
     */
    bool loadFromString(const std::string& configStr);
    
    /**
     * @brief 获取字符串值
     */
    std::string getString(const std::string& key, const std::string& defaultValue = "") const;
    
    /**
     * @brief 获取整数值
     */
    int getInt(const std::string& key, int defaultValue = 0) const;
    
    /**
     * @brief 获取浮点数值
     */
    double getDouble(const std::string& key, double defaultValue = 0.0) const;
    
    /**
     * @brief 获取布尔值
     */
    bool getBool(const std::string& key, bool defaultValue = false) const;
    
    /**
     * @brief 获取数组值
     */
    std::vector<std::string> getArray(const std::string& key) const;
    
    /**
     * @brief 检查键是否存在
     */
    bool hasKey(const std::string& key) const;
    
    /**
     * @brief 设置值
     */
    void setValue(const std::string& key, const std::string& value);
    
    /**
     * @brief 获取所有键
     */
    std::vector<std::string> getAllKeys() const;
    
    /**
     * @brief 清空配置
     */
    void clear();

private:
    std::map<std::string, std::string> configMap;
    
    void parseLine(const std::string& line);
    std::string trim(const std::string& str) const;
};

#endif // CONFIG_H

