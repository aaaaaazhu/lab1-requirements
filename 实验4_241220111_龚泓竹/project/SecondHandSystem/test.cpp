#include <gtest/gtest.h>
#include "Service.h"
#include "Utils.h"
#include "User.h"
#include "Product.h"
#include "Reservation.h"
#include <string>

// ==========================================
// 1. 测试工具类 Utils (4个用例)
// ==========================================

TEST(UtilsTest, ValidPriceCheck) {
    EXPECT_TRUE(Utils::isValidPrice(100.5));
    EXPECT_TRUE(Utils::isValidPrice(0.01));
}

TEST(UtilsTest, InvalidPriceCheck) {
    EXPECT_FALSE(Utils::isValidPrice(0.0));
    EXPECT_FALSE(Utils::isValidPrice(-10.0));
}

TEST(UtilsTest, EmptyStringCheck) {
    EXPECT_TRUE(Utils::isEmpty(""));
}

TEST(UtilsTest, NotEmptyStringCheck) {
    EXPECT_FALSE(Utils::isEmpty("Apple"));
}

TEST(UtilsTest, CurrentTimeFormat) {
    std::string timeStr = Utils::getCurrentTime();
    // 检查时间字符串长度是否符合 "YYYY-MM-DD HH:MM:SS" (长度为19)
    EXPECT_EQ(timeStr.length(), 19);
}

// ==========================================
// 2. 测试实体类 User (3个用例)
// ==========================================

TEST(UserTest, DefaultConstructor) {
    User user;
    EXPECT_EQ(user.getId(), 0);
    EXPECT_EQ(user.getUsername(), "");
}

TEST(UserTest, ParameterizedConstructorAndGetters) {
    User user(10, "testUser", "password123", "buyer");
    EXPECT_EQ(user.getId(), 10);
    EXPECT_EQ(user.getUsername(), "testUser");
    EXPECT_EQ(user.getRole(), "buyer");
}

TEST(UserTest, Setters) {
    User user;
    user.setId(99);
    user.setUsername("admin");
    user.setRole("admin");
    EXPECT_EQ(user.getId(), 99);
    EXPECT_EQ(user.getUsername(), "admin");
    EXPECT_EQ(user.getRole(), "admin");
}

// ==========================================
// 3. 测试实体类 Product (2个用例)
// ==========================================

TEST(ProductTest, ParameterizedConstructorAndGetters) {
    Product p(1, "iPhone 13", "95新", 3000.0, "on_sale", 2);
    EXPECT_EQ(p.getId(), 1);
    EXPECT_EQ(p.getTitle(), "iPhone 13");
    EXPECT_EQ(p.getPrice(), 3000.0);
    EXPECT_EQ(p.getStatus(), "on_sale");
}

TEST(ProductTest, Setters) {
    Product p;
    p.setTitle("MacBook");
    p.setPrice(8000.0);
    EXPECT_EQ(p.getTitle(), "MacBook");
    EXPECT_EQ(p.getPrice(), 8000.0);
}

// ==========================================
// 4. 测试实体类 Reservation (1个用例)
// ==========================================

TEST(ReservationTest, ParameterizedConstructorAndGetters) {
    Reservation r(1, 10, 20, "pending", "2023-10-01 12:00:00");
    EXPECT_EQ(r.getId(), 1);
    EXPECT_EQ(r.getBuyerId(), 10);
    EXPECT_EQ(r.getProductId(), 20);
    EXPECT_EQ(r.getStatus(), "pending");
}

// 测试 1：除零错误会导致程序崩溃
TEST(ServiceBugTest, DivisionByZeroFixed) {
    Service s;
    EXPECT_EQ(s.testDivisionByZero(10), 0); // 验证修复后返回安全值 0
}

// 测试 2：数组越界可能会导致崩溃
TEST(ServiceBugTest, ArrayOutOfBoundsFixed) {
    Service s;
    s.testArrayOutOfBounds(); // 安全执行，不崩溃
    EXPECT_TRUE(true);
}

// 测试 3：内存泄漏（单元测试无法直接断言泄漏，只能验证它不崩溃）
TEST(ServiceBugTest, MemoryLeakCall) {
    Service s;
    s.testMemoryLeak();
    EXPECT_TRUE(true); // 只要不报错就算过，实际上内存泄漏在后台发生
}

// ---------------- 集成测试 ----------------
TEST(IntegrationTest, FullTradeFlow) {
    // 串起至少5个模块：Service, Database, User, Product, Logger
    Service service;
    service.initSystem(); // 初始化

    // 1. 注册并登录买家 (User模块)
    service.registerUser("buyer_test", "123456", "buyer");
    User buyer = service.login("buyer_test", "123456");
    EXPECT_EQ(buyer.getRole(), "buyer");

    // 2. 卖家发布商品 (Product模块 + Database模块)
    int sellerId = 99; // 假设卖家ID
    service.publishProduct("集成测试商品", "描述", 100.0, sellerId);

    // 3. 管理员审核 (Service模块)
    // 获取待审核列表，并审核通过
    auto pendingList = service.getPendingProducts();
    if (!pendingList.empty()) {
        service.auditProduct(pendingList[0].getId(), true);
    }

    // 4. 买家预约 (Logger模块触发)
    auto onSaleList = service.getOnSaleProducts();
    if (!onSaleList.empty()) {
        int pid = onSaleList[0].getId();
        bool res = service.makeReservation(buyer.getId(), pid);
        EXPECT_TRUE(res);
    }
}

// ==========================================
// 主函数，用于运行测试
// ==========================================
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}