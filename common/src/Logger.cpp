#include "Logger.h"
#include <algorithm>
#include <mutex>

#ifdef _WIN32
// ERROR宏已在Logger.h中取消定义，这里直接包含windows.h
#include <windows.h>
#endif

Logger::~Logger() {
    cleanup();
}

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

void Logger::initialize(const std::string& logFile, LogLevel level, bool enableConsole) {
    std::lock_guard<std::mutex> lock(logMutex);
    
    if (initialized) {
        cleanup();
    }
    
    currentLevel = level;
    consoleEnabled = enableConsole;
    
    // 设置控制台编码以支持中文
    if (consoleEnabled) {
        setupConsoleEncoding();
    }
    
    // 打开日志文件
    if (!logFile.empty()) {
        this->logFile = std::make_unique<std::ofstream>(logFile, std::ios::app);
        if (!this->logFile->is_open()) {
            std::cerr << "警告: 无法打开日志文件: " << logFile << std::endl;
            this->logFile.reset();
        } else {
            // 设置文件流为UTF-8编码
            #ifdef _WIN32
            // Windows下需要设置文件为UTF-8模式
            #endif
        }
    }
    
    initialized = true;
}

void Logger::setLogLevel(LogLevel level) {
    std::lock_guard<std::mutex> lock(logMutex);
    currentLevel = level;
}

void Logger::setEnableConsole(bool enable) {
    std::lock_guard<std::mutex> lock(logMutex);
    consoleEnabled = enable;
    if (enable) {
        setupConsoleEncoding();
    }
}

void Logger::log(LogLevel level, 
                 const std::string& file, 
                 int line, 
                 const std::string& function,
                 const std::string& message) {
    // 检查日志级别
    if (level < currentLevel) {
        return;
    }
    
    std::lock_guard<std::mutex> lock(logMutex);
    
    if (!initialized) {
        // 如果未初始化，使用默认设置
        initialize("", LogLevel::INFO, true);
    }
    
    // 格式化日志消息
    std::ostringstream logStream;
    logStream << "[" << getCurrentTime() << "] "
              << "[" << getLevelString(level) << "] "
              << "[" << getFileName(file) << ":" << line << "] "
              << "[" << function << "] "
              << message
              << std::endl;
    
    std::string logMessage = logStream.str();
    
    // 输出到控制台
    if (consoleEnabled) {
        // 使用临时变量避免ERROR宏展开
        const LogLevel errorLevel = static_cast<LogLevel>(3); // ERROR = 3
        if (level >= errorLevel) {
            std::cerr << logMessage;
        } else {
            std::cout << logMessage;
        }
    }
    
    // 输出到文件
    if (logFile && logFile->is_open()) {
        *logFile << logMessage;
        logFile->flush();
    }
}

void Logger::cleanup() {
    std::lock_guard<std::mutex> lock(logMutex);
    if (logFile && logFile->is_open()) {
        logFile->close();
    }
    logFile.reset();
    initialized = false;
}

std::string Logger::getLevelString(LogLevel level) const {
    // 使用 switch 语句，对于 ERROR 级别使用数值避免宏展开问题
    switch (static_cast<int>(level)) {
        case 0: return "DEBUG";
        case 1: return "INFO ";
        case 2: return "WARN ";
        case 3: return "ERROR";  // 使用数值避免 Windows ERROR 宏冲突
        default: return "UNKNOWN";
    }
}

std::string Logger::getCurrentTime() const {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    oss << "." << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}

std::string Logger::getFileName(const std::string& filePath) const {
    // 提取文件名（去除路径）
    size_t pos = filePath.find_last_of("/\\");
    if (pos != std::string::npos) {
        return filePath.substr(pos + 1);
    }
    return filePath;
}

void Logger::setupConsoleEncoding() const {
#ifdef _WIN32
    // Windows下设置控制台为UTF-8编码以支持中文
    SetConsoleOutputCP(65001); // UTF-8
    SetConsoleCP(65001);
    // 注意：不设置_setmode，因为会导致输出格式问题
    // 只设置代码页即可支持UTF-8输出
#endif
}

