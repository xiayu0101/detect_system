#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <iostream>
#include <sstream>
#include <mutex>
#include <memory>
#include <iomanip>
#include <ctime>
#include <chrono>


/**
 * @brief 日志级别枚举
 */
enum class LogLevel {
    DEBUG = 0,
    INFO = 1,
    WARN = 2,
    ERROR = 3
};

/**
 * @brief 日志类 - 支持文件名、行号、函数名显示，支持中文输出
 */
class Logger {
public:
    /**
     * @brief 获取Logger单例
     */
    static Logger& getInstance();
    
    /**
     * @brief 初始化Logger
     * @param logFile 日志文件路径，空字符串表示只输出到控制台
     * @param level 最低日志级别
     * @param enableConsole 是否输出到控制台
     */
    void initialize(const std::string& logFile = "", 
                   LogLevel level = LogLevel::INFO,
                   bool enableConsole = true);
    
    /**
     * @brief 设置日志级别
     */
    void setLogLevel(LogLevel level);
    
    /**
     * @brief 设置是否输出到控制台
     */
    void setEnableConsole(bool enable);
    
    /**
     * @brief 记录日志（内部方法）
     */
    void log(LogLevel level, 
             const std::string& file, 
             int line, 
             const std::string& function,
             const std::string& message);
    
    /**
     * @brief 清理资源
     */
    void cleanup();

private:
    Logger() = default;
    ~Logger();
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    
    std::string getLevelString(LogLevel level) const;
    std::string getCurrentTime() const;
    std::string getFileName(const std::string& filePath) const;
    void setupConsoleEncoding() const;
    
    std::mutex logMutex;
    std::unique_ptr<std::ofstream> logFile;
    LogLevel currentLevel;
    bool consoleEnabled;
    bool initialized;
};

/**
 * @brief 日志宏定义 - 自动获取文件名、行号、函数名
 */
#define LOG_DEBUG(msg) \
    do { \
        std::ostringstream oss; \
        oss << msg; \
        Logger::getInstance().log(LogLevel::DEBUG, __FILE__, __LINE__, __FUNCTION__, oss.str()); \
    } while(0)

#define LOG_INFO(msg) \
    do { \
        std::ostringstream oss; \
        oss << msg; \
        Logger::getInstance().log(LogLevel::INFO, __FILE__, __LINE__, __FUNCTION__, oss.str()); \
    } while(0)

#define LOG_WARN(msg) \
    do { \
        std::ostringstream oss; \
        oss << msg; \
        Logger::getInstance().log(LogLevel::WARN, __FILE__, __LINE__, __FUNCTION__, oss.str()); \
    } while(0)

#define LOG_ERROR(msg) \
    do { \
        std::ostringstream oss; \
        oss << msg; \
        Logger::getInstance().log(static_cast<LogLevel>(3), __FILE__, __LINE__, __FUNCTION__, oss.str()); \
    } while(0)

#endif // LOGGER_H

