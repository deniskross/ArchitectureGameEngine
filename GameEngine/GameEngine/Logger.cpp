#include "Logger.h"

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

Logger::Logger() : m_logToFile(false) {}

Logger::~Logger() {
    if (m_logFile.is_open()) {
        m_logFile.close();
    }
}

void Logger::log(LogLevel level, const std::string& message) {
    std::string logMessage = "[" + getCurrentTime() + "] [" + levelToString(level) + "] " + message;
    
    std::cout << logMessage << std::endl;
    
    if (m_logToFile && m_logFile.is_open()) {
        m_logFile << logMessage << std::endl;
        m_logFile.flush();
    }
}

void Logger::info(const std::string& message) {
    log(LogLevel::INFO, message);
}

void Logger::warning(const std::string& message) {
    log(LogLevel::WARNING, message);
}

void Logger::error(const std::string& message) {
    log(LogLevel::ERROR, message);
}

void Logger::setLogToFile(bool enable, const std::string& filename) {
    m_logToFile = enable;
    
    if (enable) {
        if (m_logFile.is_open()) {
            m_logFile.close();
        }
        m_logFile.open(filename, std::ios::app);
        if (!m_logFile.is_open()) {
            std::cerr << "Failed to open log file: " << filename << std::endl;
            m_logToFile = false;
        }
    } else {
        if (m_logFile.is_open()) {
            m_logFile.close();
        }
    }
}

std::string Logger::getCurrentTime() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time), "%H:%M:%S");
    ss << '.' << std::setfill('0') << std::setw(3) << ms.count();
    
    return ss.str();
}

std::string Logger::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}
