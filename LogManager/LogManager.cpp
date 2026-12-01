//
// Created by jessi on 2026/12/1.
//
#include "LogManager.h"

#include <ctime>
#include <iostream>

namespace
{
    std::string levelToString(LogLevel level){
        switch (level) {
            case LogLevel::LOG_INFO:
                return "INFO";
            case LogLevel::LOG_WARNING:
                return "WARNING";
            case LogLevel::LOG_ERROR:
                return "ERROR";
            case LogLevel::LOG_DEBUG:
                return "DEBUG";
        }
        return "UNKNOWN";
    }

    std::string getCurrentTime(){
        std::time_t t = std::time(nullptr);
        std::tm tm_buf{};
#if defined(_WIN32)
        localtime_s(&tm_buf, &t);
#else
        localtime_r(&t, &tm_buf);
#endif
        char buf[32];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm_buf);
        return buf;
    }
}

LogManager& LogManager::getInstance() {
    static LogManager instance;
    return instance;
}

LogManager::~LogManager() {
    if (file_.is_open()) {
        file_.close();
    }
}

bool LogManager::init(const std::string& filename) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (file_.is_open()) {
        file_.close();
    }
    file_.open(filename, std::ios::out | std::ios::app);
    return file_.is_open();
}


void LogManager::setConsoleOutput(bool enable) {
    std::lock_guard<std::mutex> lock(mutex_);
    console_ = enable;
}

void LogManager::writeLog(LogLevel level, const char* file, int line,const char* func,
                       const std::string& msg) {
    std::lock_guard<std::mutex> lock(mutex_);

    std::ostringstream line_oss;
    line_oss << "[" << getCurrentTime() << "] "
             << "[" << levelToString(level) << "] "
             << file << ":" << line
             << " " << func << "()"
             << " - " << msg;

    const std::string line_str = line_oss.str();

    if (console_) {
        std::cout << line_str << std::endl;
    }
    if (file_.is_open()) {
        file_ << line_str << std::endl;
    }
}

LogStream::LogStream(LogLevel level, const char* file, int line,const char* func)
    : level_(level), file_(file), line_(line) , func_(func) {}

LogStream::~LogStream() {
    LogManager::getInstance().writeLog(level_, file_, line_, func_,oss_.str());
}