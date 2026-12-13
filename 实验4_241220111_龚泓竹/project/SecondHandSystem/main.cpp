#include <iostream>
#include <string>
#include <limits>
#include "Service.h"

// 清屏函数
void clearScreen() 
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// 暂停函数
void pauseScreen() 
{
    std::cout << "\n按回车键继续...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

// 买家菜单
void buyerMenu(Service& service, User& currentUser) 
{
    int choice;
    while (true)
    {
        clearScreen();
        std::cout << "========== 买家中心 ==========\n";
        std::cout << "1. 浏览在售商品\n";
        std::cout << "2. 预约商品\n";
        std::cout << "3. 我的预约\n";
        std::cout << "4. 查看商品详情\n";
        std::cout << "5. 多条件搜索商品\n";
        std::cout << "0. 退出登录\n";
        std::cout << "==============================\n";
        std::cout << "请输入选项: ";
        std::cin >> choice;

        if (choice == 0) break;

        if (choice == 1)
        {
            clearScreen();
            auto products = service.getOnSaleProducts();
            std::cout << "--- 在售商品列表 ---\n";
            if (products.empty()) std::cout << "暂无在售商品。\n";
            for (const auto& p : products) 
            {
                std::cout << p.toString() << "\n";
            }
            pauseScreen();
        }
        else if (choice == 2)
        {
            clearScreen();
            std::cout << "请输入要预约的商品ID: ";
            int pid;
            std::cin >> pid;
            if (service.makeReservation(currentUser.getId(), pid))
            {
                std::cout << "预约申请已发送！请等待卖家确认。\n";
            }
            pauseScreen();
        }
        else if (choice == 3) 
        {
            Utils::clearScreen(); // 改用 Utils
            auto resList = service.getMyReservations(currentUser.getId());
            std::cout << "--- 我的预约记录 ---\n";
            if (resList.empty()) 
            {
                std::cout << "暂无预约记录。\n";
            }
            else {
                for (const auto& r : resList)
                {
                    std::cout << r.toString() << "\n";
                }
                std::cout << "\n是否取消某个预约？(1:是 0:否): ";
                int cancelChoice;
                std::cin >> cancelChoice;
                if (cancelChoice == 1)
                {
                    std::cout << "请输入要取消的预约记录ID (注意是预约ID，不是商品ID): ";
                    int resId, prodId;
                    std::cin >> resId >> prodId;
                    if (service.cancelReservation(resId, prodId)) 
                    {
                        std::cout << "取消成功，商品已恢复在售状态。\n";
                    }
                    else 
                    {
                        std::cout << "取消失败。\n";
                    }
                }
            }
            pauseScreen();
        }
        else if (choice == 4)
        {
            clearScreen();
            std::cout << "请输入要查看的商品ID: ";
            int pid;
            std::cin >> pid;

            Product p = service.getProductById(pid); 
            if (p.getId() != -1) 
            {
                std::cout << "========== 商品详情 ==========\n";
                std::cout << "商品名称: " << p.getTitle() << "\n";
                std::cout << "商品描述: " << p.getDescription() << "\n";
                std::cout << "商品价格: ￥" << p.getPrice() << "\n";
                std::cout << "当前状态: " << p.getStatus() << "\n";
                std::cout << "所属卖家ID: " << p.getSellerId() << "\n";
                std::cout << "==============================\n";
            }
            else 
            {
                std::cout << "商品不存在。\n";
            }
            pauseScreen();
        }
        else if (choice == 5)
        {
            clearScreen();
            std::string kw;
            double minP, maxP;
            std::cout << "请输入搜索关键词(不输入直接回车): ";
            std::cin.ignore(); // 清除回车
            std::getline(std::cin, kw);
            std::cout << "请输入最低价(输入0忽略): "; std::cin >> minP;
            std::cout << "请输入最高价(输入0忽略): "; std::cin >> maxP;

            auto searchRes = service.searchProducts(kw, minP, maxP);
            std::cout << "\n--- 搜索结果 ---\n";
            for (const auto& p : searchRes) 
            {
                std::cout << p.toString() << "\n";
            }
            if (searchRes.empty()) std::cout << "未找到符合条件的商品。\n";
            pauseScreen();
        }
    }
}

// 卖家菜单
void sellerMenu(Service& service, User& currentUser)
{
    int choice;
    while (true)
    {
        clearScreen();
        std::cout << "========== 卖家中心 ==========\n";
        std::cout << "1. 发布商品\n";
        std::cout << "2. 我的商品\n";
        std::cout << "3. 处理待确认预约\n";
        std::cout << "4. 修改商品价格\n";
        std::cout << "5. 查看我的销售统计\n";
        std::cout << "0. 退出登录\n";
        std::cout << "==============================\n";
        std::cout << "请输入选项: ";
        std::cin >> choice;

        if (choice == 0) break;

        if (choice == 1) 
        {
            clearScreen();
            std::string title, desc;
            double price;
            std::cout << "请输入商品标题: "; std::cin >> title;
            std::cout << "请输入商品描述: "; std::cin >> desc;
            std::cout << "请输入价格: "; std::cin >> price;
            if (service.publishProduct(title, desc, price, currentUser.getId()))
            {
                std::cout << "发布成功！等待管理员审核。\n";
            }
            pauseScreen();
        }
        else if (choice == 2) 
        {
            clearScreen();
            auto products = service.getMyProducts(currentUser.getId());
            std::cout << "--- 我的商品列表 ---\n";
            if (products.empty()) std::cout << "您还没有发布过商品。\n";
            for (const auto& p : products) 
            {
                std::cout << p.toString() << "\n";
            }
            pauseScreen();
        }
        else if (choice == 3)
        {
            clearScreen();
            auto pendingResList = service.getSellerPendingReservations(currentUser.getId());
            std::cout << "--- 待确认的预约申请 ---\n";
            if (pendingResList.empty()) 
            {
                std::cout << "暂无买家申请预约。\n";
            }
            else 
            {
                for (const auto& r : pendingResList)
                {
                    std::cout << r.toString() << "\n";
                }
                std::cout << "\n请输入要处理的预约ID (输入0取消): ";
                int resId;
                std::cin >> resId;
                if (resId != 0) 
                {
                    std::cout << "1. 同意确认   2. 拒绝\n请选择: ";
                    int action;
                    std::cin >> action;
                    // 由于输入只有预约ID，我们需要查一下商品ID，或者让卖家顺便输入商品ID
                    std::cout << "请输入对应的商品ID: ";
                    int prodId;
                    std::cin >> prodId;

                    if (action == 1)
                    {
                        if (service.confirmReservation(resId, prodId)) std::cout << "已确认交易，商品锁定。\n";
                    }
                    else if (action == 2)
                    {
                        if (service.rejectReservation(resId, prodId)) std::cout << "已拒绝，商品重新上架。\n";
                    }
                }
            }
            pauseScreen();
        }
        else if (choice == 4) 
        {
            clearScreen();
            std::cout << "请输入要修改价格的商品ID: ";
            int pid; std::cin >> pid;
            std::cout << "请输入新价格: ";
            double newP; std::cin >> newP;
            if (service.modifyProductPrice(pid, newP)) std::cout << "价格修改成功！\n";
            else std::cout << "修改失败。\n";
            pauseScreen();
        }
        else if (choice == 5)
        {
            clearScreen();
            int sales = service.getSellerSalesStats(currentUser.getId());
            std::cout << "========== 数据看板 ==========\n";
            std::cout << "您累计已售出商品: " << sales << " 件\n";
            std::cout << "==============================\n";
            pauseScreen();
        }
    }
}

// 管理员菜单
void adminMenu(Service& service, User& currentUser)
{
    int choice;
    while (true)
    {
        clearScreen();
        std::cout << "========== 管理员后台 ==========\n";
        std::cout << "1. 查看待审核商品\n";
        std::cout << "2. 强制下架违规商品\n";
        std::cout << "0. 退出登录\n";
        std::cout << "================================\n";
        std::cout << "请输入选项: ";
        std::cin >> choice;

        if (choice == 0) break;

        if (choice == 1) 
        {
            clearScreen();
            // 调用 Service 层获取待审核列表
            auto pendingList = service.getPendingProducts();
            std::cout << "--- 待审核商品列表 ---\n";
            if (pendingList.empty())
            {
                std::cout << "当前没有待审核的商品。\n";
            }
            else 
            {
                for (const auto& p : pendingList)
                {
                    std::cout << p.toString() << "\n";
                }
                std::cout << "\n请输入要审核的商品ID (输入0取消): ";
                int pid;
                std::cin >> pid;
                if (pid != 0) 
                {
                    std::cout << "1. 审核通过   2. 驳回\n请选择: ";
                    int action;
                    std::cin >> action;
                    if (action == 1)
                    {
                        if (service.auditProduct(pid, true)) std::cout << "审核通过！商品已上架。\n";
                        else std::cout << "操作失败！\n";
                    }
                    else if (action == 2) 
                    {
                        if (service.auditProduct(pid, false)) std::cout << "已驳回！商品退回草稿。\n";
                        else std::cout << "操作失败！\n";
                    }
                }
            }
            pauseScreen();
        }
        else if (choice == 2) 
        {
            clearScreen();
            std::cout << "请输入要强制下架的违规商品ID: ";
            int pid;
            std::cin >> pid;
            // 调用 Service 层的强制下架
            if (service.banProductByAdmin(pid))
            {
                std::cout << "已成功强制下架该商品！\n";
            }
            else
            {
                std::cout << "下架失败，请检查商品ID是否正确。\n";
            }
            pauseScreen();
        }
    }
}

int main() 
{
    Service service;
    if (!service.initSystem())
    {
        std::cerr << "系统初始化失败，程序退出。\n";
        return -1;
    }

    int choice;
    while (true)
    {
        clearScreen();
        std::cout << "========== 二手交易系统 ==========\n";
        std::cout << "1. 登录\n";
        std::cout << "2. 注册\n";
        std::cout << "0. 退出系统\n";
        std::cout << "==================================\n";
        std::cout << "请选择: ";
        std::cin >> choice;

        if (choice == 0) break;

        if (choice == 1) 
        {
            clearScreen();
            std::string user, pass;
            std::cout << "用户名: "; std::cin >> user;
            std::cout << "密  码: "; std::cin >> pass;

            User loggedInUser = service.login(user, pass);
            if (loggedInUser.getId() != -1) 
            {
                std::cout << "登录成功！欢迎, " << loggedInUser.getUsername() << "\n";
                pauseScreen();
                if (loggedInUser.getRole() == "buyer") 
                {
                    buyerMenu(service, loggedInUser);
                }
                else if (loggedInUser.getRole() == "seller")
                {
                    sellerMenu(service, loggedInUser);
                }
                else if (loggedInUser.getRole() == "admin")
                {
                    adminMenu(service, loggedInUser); 
                }
                else
                {
                    std::cout << "未知角色！\n";
                    pauseScreen();
                }
            }
            else 
            {
                std::cout << "登录失败，用户名或密码错误！\n";
                pauseScreen();
            }
        }
        else if (choice == 2)
        {
            clearScreen();
            std::string user, pass, role;
            std::cout << "用户名: "; std::cin >> user;
            std::cout << "密  码: "; std::cin >> pass;
            std::cout << "角色 (buyer/seller/admin): "; std::cin >> role;
            if (service.registerUser(user, pass, role))
            {
                std::cout << "注册成功！请登录。\n";
            }
            pauseScreen();
        }
    }
    return 0;
}