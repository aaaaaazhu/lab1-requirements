#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

// 商品实体类，对应数据库中的 products 表
class Product 
{
private:
    int _id;                // 商品唯一ID
    std::string _title;     // 商品标题
    std::string _description;// 商品详细描述
    double _price;          // 商品价格
    std::string _status;    // 状态：草稿(draft)/待审核(pending)/在售(on_sale)/已预订(reserved)/已售出(sold)/违规下架(banned)
    int _sellerId;          // 卖家的用户ID，外键

public:
    // 默认构造函数
    Product();

    // 全参构造函数
    Product(int id, const std::string& title, const std::string& description, 
        double price, const std::string& status, int sellerId);

    // 析构函数
    ~Product();

    // Getter 方法
    int getId() const;
    std::string getTitle() const;
    std::string getDescription() const;
    double getPrice() const;
    std::string getStatus() const;
    int getSellerId() const;

    // Setter 方法
    void setId(int id);
    void setTitle(const std::string& title);
    void setDescription(const std::string& description);
    void setPrice(double price);
    void setStatus(const std::string& status);
    void setSellerId(int sellerId);

    // 转换为字符串展示
    std::string toString() const;
};

#endif // PRODUCT_H#pragma once