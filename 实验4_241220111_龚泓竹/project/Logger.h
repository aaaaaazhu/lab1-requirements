#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <mutex>
#include <iostream>

// 单例模式日志类
class Logger
{
private:
    std::ofstream _file;
    std::mutex _mtx;

    // 私有构造
    Logger();
    ~Logger();
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

public:
    static Logger& getInstance();

    // 记录操作日志
    void log(const std::string& user, const std::string& action, const std::string& detail);
};

#endif // LOGGER_H#pragma once