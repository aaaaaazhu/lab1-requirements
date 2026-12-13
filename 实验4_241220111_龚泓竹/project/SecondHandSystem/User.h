#ifndef USER_H
#define USER_H

#include <string>
#include <iostream>

// 用户实体类，对应数据库中的 users 表
class User 
{
private:
    int _id;                // 用户唯一ID (主键)
    std::string _username;  // 用户名，必须唯一
    std::string _password;  // 密码 (实际项目应加密，此处为模拟)
    std::string _role;      // 角色：买家 (buyer) / 卖家 (seller) / 管理员 (admin)

public:
    // 默认构造函数
    User();

    // 全参构造函数
    User(int id, const std::string& username, const std::string& password, const std::string& role);

    // 析构函数
    ~User();

    // Getter 方法
    int getId() const;
    std::string getUsername() const;
    std::string getPassword() const;
    std::string getRole() const;

    // Setter 方法
    void setId(int id);
    void setUsername(const std::string& username);
    void setPassword(const std::string& password);
    void setRole(const std::string& role);

    // 将对象转换为字符串，方便控制台调试打印
    std::string toString() const;
};

#endif // USER_Hragma once