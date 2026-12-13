#include "User.h"

// 默认构造函数实现
User::User() : _id(0), _username(""), _password(""), _role("")
{
}

// 全参构造函数实现
User::User(int id, const std::string& username, const std::string& password, 
    const std::string& role)
    : _id(id), _username(username), _password(password), _role(role)
{
}

// 析构函数实现
User::~User() {
}

// Getter 实现
int User::getId() const { return _id; }
std::string User::getUsername() const { return _username; }
std::string User::getPassword() const { return _password; }
std::string User::getRole() const { return _role; }

// Setter 实现
void User::setId(int id) { _id = id; }
void User::setUsername(const std::string& username) { _username = username; }
void User::setPassword(const std::string& password) { _password = password; }
void User::setRole(const std::string& role) { _role = role; }

// toString 实现，格式化输出用户信息
std::string User::toString() const
{
    return "User [ID=" + std::to_string(_id) +
        ", Username=" + _username +
        ", Role=" + _role + "]";
}