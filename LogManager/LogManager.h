//
// Created by jessi on 2026/12/1.
//

#ifndef WORK_TOOLBOX_LOGMANAGER_H
#define WORK_TOOLBOX_LOGMANAGER_H
#include <fstream>
#include <mutex>
#include <sstream>
#include <string>

// 日志等级
enum LogLevel {
    LOG_INFO,
    LOG_WARNING,
    LOG_ERROR,
    LOG_DEBUG
};



class LogManager {
public:
    static LogManager &getInstance();

    bool init(const std::string& logPath);

    void setConsoleOutput(bool enable);

    void writeLog(LogLevel level,const char* file,int line,const char* func,const std::string& message);

private:
    LogManager() = default;
    ~LogManager();

    LogManager(const LogManager&) = delete;
    LogManager& operator=(const LogManager&) = delete;

    std::ofstream file_;
    std::mutex mutex_;
    bool console_ = false;

};

class LogStream {

public:
    LogStream(LogLevel level, const char* file,int line,const char* func);
    ~LogStream();
    LogStream(const LogStream&) = delete;
    LogStream& operator=(const LogStream&) = delete;

    template<typename T>
    LogStream& operator<<(const T& value) {
        oss_ << value;
        return *this;
    }

private:
    LogLevel level_;
    const char* file_;
    int line_;
    const char* func_;
    std::ostringstream oss_;
};

#define LOGINFO  LogStream(LogLevel::LOG_INFO,__FILE__,__LINE__, __func__)
#define LOGWARNING LogStream(LogLevel::LOG_WARNING,__FILE__,__LINE__, __func__)
#define LOGERROR  LogStream(LogLevel::LOG_ERROR,__FILE__,__LINE__, __func__)
#define LOGDEBUG  LogStream(LogLevel::LOG_DEBUG,__FILE__,__LINE__, __func__)

#endif //WORK_TOOLBOX_LOGMANAGER_H
