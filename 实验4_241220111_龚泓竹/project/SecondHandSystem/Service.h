#ifndef SERVICE_H
#define SERVICE_H

#include "Database.h"
#include "User.h"
#include "Product.h"
#include "Reservation.h"
#include "Logger.h"
#include "Utils.h"
#include <mutex>
#include <string>
#include <vector>

// 业务逻辑类，处理核心功能，并保证数据一致性与并发安全
class Service 
{
private:
    Database _db;       // 数据库实例
    std::mutex _mtx;    // 互斥锁，用于处理并发预约

public:
    Service();
    ~Service();

    void testMemoryLeak();
    int testDivisionByZero(int a);
    void testArrayOutOfBounds();

    // 初始化数据库
    bool initSystem();

    // ---------------- 用户模块 ----------------
    // 登录，成功返回用户对象，失败返回空角色对象
    User login(const std::string& username, const std::string& password);
    // 注册，成功返回 true
    bool registerUser(const std::string& username, const std::string& password, 
        const std::string& role);

    // ---------------- 商品模块 ----------------
    // 卖家发布商品（默认状态为 pending 待审核）
    bool publishProduct(const std::string& title, const std::string& desc, 
        double price, int sellerId);
    // 买家获取在售商品列表
    std::vector<Product> getOnSaleProducts();
    // 卖家获取自己的商品列表
    std::vector<Product> getMyProducts(int sellerId);
    // 根据ID获取商品详情
    Product getProductById(int id);
    std::vector<Product> searchProducts(const std::string& keyword, 
        double minPrice, double maxPrice);
    bool modifyProductPrice(int productId, double newPrice);
    int getSellerSalesStats(int sellerId);

    // ---------------- 管理员模块 ----------------
    // 获取所有待审核的商品
    std::vector<Product> getPendingProducts();
    // 审核商品（通过/驳回）
    bool auditProduct(int productId, bool isPass);
    // 强制下架商品
    bool banProductByAdmin(int productId);

    // ---------------- 预约模块 (核心) ----------------
    // 买家预约商品
    bool makeReservation(int buyerId, int productId);
    // 买家取消预约
    bool cancelReservation(int reservationId, int productId);
    // 卖家确认交易完成
    bool completeTransaction(int productId);
    // 获取买家的预约记录
    std::vector<Reservation> getMyReservations(int buyerId);
    // 卖家确认预约
    bool confirmReservation(int reservationId, int productId);
    // 卖家拒绝预约
    bool rejectReservation(int reservationId, int productId);
    // 卖家获取待处理预约列表
    std::vector<Reservation> getSellerPendingReservations(int sellerId);
};

#endif // SERVICE_H