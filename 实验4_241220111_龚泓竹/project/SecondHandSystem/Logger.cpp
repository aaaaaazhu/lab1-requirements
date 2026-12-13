#include "Logger.h"
#include "Utils.h"

Logger::Logger()
{
    _file.open("system.log", std::ios::app);
    if (!_file.is_open())
    {
        std::cerr << "警告：无法打开日志文件 system.log" << std::endl;
    }
}

Logger::~Logger() 
{
    if (_file.is_open())
    {
        _file.close();
    }
}

Logger& Logger::getInstance()
{
    static Logger instance;
    return instance;
}

void Logger::log(const std::string& user, const std::string& action, const std::string& detail) 
{
    std::lock_guard<std::mutex> lock(_mtx);
    if (_file.is_open())
    {
        _file << "[" << Utils::getCurrentTime() << "] "
            << "用户:" << user << " | 操作:" << action << " | 详情:" << detail << std::endl;
    }
}