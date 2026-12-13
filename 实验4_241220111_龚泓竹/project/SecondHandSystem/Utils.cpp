#include "Utils.h"
#include <limits>

std::string Utils::getCurrentTime()
{
    time_t now = time(0);
    struct tm tstruct;
    char buf[80];
    // 适配 Windows 的安全函数
    localtime_s(&tstruct, &now);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tstruct);
    return std::string(buf);
}

bool Utils::isValidPrice(double price) 
{
    return price > 0.0;
}

bool Utils::isEmpty(const std::string& str) 
{
    return str.empty();
}

void Utils::clearScreen() 
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}