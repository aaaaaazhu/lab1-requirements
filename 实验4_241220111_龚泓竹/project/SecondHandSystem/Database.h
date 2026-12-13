#ifndef DATABASE_H
#define DATABASE_H

extern "C" 
{
#include "sqlite3.h"
}
#include <string>
#include <vector>
#include "User.h"
#include "Product.h"
#include "Reservation.h"

// 数据库操作类，封装所有的 SQLite 增删改查操作
class Database 
{
private:
    sqlite3* _db; // SQLite 数据库连接句柄

public:
    Database();
    ~Database();

    // 初始化数据库并创建表
    bool init(const std::string& dbPath);

    // 关闭数据库连接
    void close();

    // ---------------- 用户操作 ----------------
    // 注册用户
    bool addUser(const User& user);
    // 根据用户名查询用户（用于登录）
    User getUserByUsername(const std::string& username);
    // 检查用户名是否存在
    bool checkUserExists(const std::string& username);

    // ---------------- 商品操作 ----------------
    // 插入新商品（卖家发布）
    bool addProduct(const Product& product);
    // 根据 ID 获取商品
    Product getProductById(int id);
    // 获取所有在售商品（买家首页浏览）
    std::vector<Product> getOnSaleProducts();
    // 获取某个卖家发布的商品（我的商品）
    std::vector<Product> getProductsBySeller(int sellerId);
    // 更新商品状态（核心逻辑，如：审核通过、下架、预约锁单等）
    bool updateProductStatus(int productId, const std::string& newStatus);
    // 获取所有待审核的商品 (管理员用)
    std::vector<Product> getPendingProducts();
    // 强制下架商品 (管理员用)
    bool banProduct(int productId);
    // 多条件组合查询商品
    std::vector<Product> searchProducts(const std::string& keyword, 
        double minPrice, double maxPrice);
    bool updateProductPrice(int productId, double newPrice);
    // 统计卖家售出数量
    int getTotalSalesCount(int sellerId); 

    // ---------------- 预约操作 ----------------
    // 插入预约记录
    bool addReservation(const Reservation& reservation);
    // 获取某个买家的所有预约记录
    std::vector<Reservation> getReservationsByBuyer(int buyerId);
    // 获取某个卖家名下所有待确认的预约记录（供卖家处理）
    std::vector<Reservation> getPendingReservationsForSeller(int sellerId);
    // 更新预约记录状态
    bool updateReservationStatus(int reservationId, const std::string& newStatus);
};

#endif // DATABASE_H#pragma once