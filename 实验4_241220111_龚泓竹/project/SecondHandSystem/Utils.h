#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <ctime>
#include <iostream>

class Utils {
public:
    // 获取当前时间字符串 YYYY-MM-DD HH:MM:SS
    static std::string getCurrentTime();
    // 验证价格是否合法（大于0）
    static bool isValidPrice(double price);
    // 验证字符串是否为空
    static bool isEmpty(const std::string& str);
    // 安全清屏
    static void clearScreen();
};

#endif // UTILS_H#pragma once