#include "Service.h"
#include <iostream>
#include <ctime>

Service::Service() {}
Service::~Service() {}

bool Service::initSystem()
{
    // 初始化数据库文件，会在运行目录下生成 second_hand.db
    return _db.init("D:\\second_hand.db");
}

// ------------------- 用户模块 -------------------

User Service::login(const std::string& username, const std::string& password) 
{
    User user = _db.getUserByUsername(username);
    // 验证密码是否一致
    if (user.getId() != -1 && user.getPassword() == password) 
    {
        return user;
    }
    return User(-1, "", "", ""); // 登录失败
}

bool Service::registerUser(const std::string& username, const std::string& password, 
    const std::string& role) 
{
    if (_db.checkUserExists(username))
    {
        std::cout << "注册失败：用户名已存在！\n";
        return false;
    }
    User newUser(0, username, password, role);
    return _db.addUser(newUser);
}

// ------------------- 商品模块 -------------------

bool Service::publishProduct(const std::string& title, const std::string& desc, 
    double price, int sellerId) 
{
    if (Utils::isEmpty(title) || !Utils::isValidPrice(price))
    {
        return false;
    }
    Product p(0, title, desc, price, "pending", sellerId);
    bool success = _db.addProduct(p);
    if (success) 
    {
        Logger::getInstance().log(std::to_string(sellerId), "发布商品", title);
    }
    return success;
}

std::vector<Product> Service::getOnSaleProducts() 
{
    return _db.getOnSaleProducts();
}

std::vector<Product> Service::getMyProducts(int sellerId)
{
    return _db.getProductsBySeller(sellerId);
}

Product Service::getProductById(int id)
{
    return _db.getProductById(id);
}

std::vector<Product> Service::searchProducts(const std::string& keyword, 
    double minPrice, double maxPrice) 
{
    return _db.searchProducts(keyword, minPrice, maxPrice);
}

bool Service::modifyProductPrice(int productId, double newPrice) 
{
    if (newPrice <= 0) return false;
    return _db.updateProductPrice(productId, newPrice);
}
int Service::getSellerSalesStats(int sellerId)
{
    return _db.getTotalSalesCount(sellerId);
}

// ------------------- 管理员模块 -------------------

std::vector<Product> Service::getPendingProducts()
{
    // 直接调用 Database 层刚刚写好的真正查询方法
    return _db.getPendingProducts();
}

bool Service::auditProduct(int productId, bool isPass) 
{
    std::string newStatus = isPass ? "on_sale" : "draft";
    bool success = _db.updateProductStatus(productId, newStatus);
    if (success) 
    {
        Logger::getInstance().log("admin", "审核商品", "商品ID:" + std::to_string(productId) + (isPass ? " 通过" : " 驳回"));
    }
    return success;
}

bool Service::cancelReservation(int reservationId, int productId)
{
    std::lock_guard<std::mutex> lock(_mtx);

    // 1. 商品恢复在售
    bool updateProduct = _db.updateProductStatus(productId, "on_sale");
    // 2. 预约记录变为已取消
    bool updateRes = _db.updateReservationStatus(reservationId, "cancelled");

    return updateProduct && updateRes;
}

// ------------------- 预约模块 -------------------

bool Service::makeReservation(int buyerId, int productId)
{
    std::lock_guard<std::mutex> lock(_mtx);
    Product p = _db.getProductById(productId);

    // 商品必须在售
    if (p.getId() == -1 || p.getStatus() != "on_sale")
    {
        return false;
    }

    // 状态改为 pending_seller（待卖家确认）
    if (!_db.updateProductStatus(productId, "pending_seller")) return false;

    // 预约记录状态存为 pending
    Reservation r(0, buyerId, productId, "pending", Utils::getCurrentTime());
    if (!_db.addReservation(r)) 
    {
        _db.updateProductStatus(productId, "on_sale"); // 失败回滚
        return false;
    }

    Logger::getInstance().log(std::to_string(buyerId), "申请预约", "商品ID:" + std::to_string(productId));
    return true;
}

bool Service::confirmReservation(int reservationId, int productId) 
{
    std::lock_guard<std::mutex> lock(_mtx);
    // 商品状态变为 reserved (已预订)
    bool updateProd = _db.updateProductStatus(productId, "reserved");
    // 预约记录变为 valid (已生效)
    bool updateRes = _db.updateReservationStatus(reservationId, "valid");

    if (updateProd && updateRes)
    {
        Logger::getInstance().log("seller", "确认预约", "预约ID:" + std::to_string(reservationId));
    }
    return updateProd && updateRes;
}

bool Service::rejectReservation(int reservationId, int productId) 
{
    std::lock_guard<std::mutex> lock(_mtx);
    // 商品恢复 on_sale (在售)
    bool updateProd = _db.updateProductStatus(productId, "on_sale");
    // 预约记录变为 rejected (已拒绝)
    bool updateRes = _db.updateReservationStatus(reservationId, "rejected");

    return updateProd && updateRes;
}

std::vector<Reservation> Service::getSellerPendingReservations(int sellerId)
{
    return _db.getPendingReservationsForSeller(sellerId);
}

bool Service::completeTransaction(int productId) 
{
    return _db.updateProductStatus(productId, "sold");
}

std::vector<Reservation> Service::getMyReservations(int buyerId) 
{
    return _db.getReservationsByBuyer(buyerId);
}

// 管理员强制下架商品
bool Service::banProductByAdmin(int productId) 
{
    // 直接调用 Database 层的强制下架方法
    return _db.banProduct(productId);
}

// ---------------- 实验四：主动植入的缺陷 ----------------

// 缺陷1：内存泄漏 (Memory Leak)
// CWE-401: 动态分配了内存但没有释放
void Service::testMemoryLeak() {
    int* leakArray = new int[100];
    leakArray[0] = 1;
    delete[] leakArray;
    // 故意忘记写 delete[] leakArray;
}

// 缺陷2：除零错误 (Division by Zero)
// CWE-369: 除以零会导致程序崩溃
int Service::testDivisionByZero(int a) {
    int b = 0;
    if (b == 0) return 0;
    return a / b; // 这里会报错
}

// 缺陷3：数组越界 (Out of Bounds)
// CWE-125: 读取或写入超出数组边界的内存
void Service::testArrayOutOfBounds() {
    int arr[5];
    for (int i = 0; i < 5; i++) { // 注意这里是 <= 5，会造成越界
        arr[i] = i;
    }
}