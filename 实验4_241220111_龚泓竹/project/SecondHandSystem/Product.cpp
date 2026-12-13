#include "Product.h"
#include <iomanip>
#include <sstream>

// 默认构造函数
Product::Product() : _id(0), _title(""), _description(""), _price(0.0), _status("draft"), _sellerId(0) {
}

// 全参构造函数
Product::Product(int id, const std::string& title, const std::string& description, double price, const std::string& status, int sellerId)
    : _id(id), _title(title), _description(description), _price(price), _status(status), _sellerId(sellerId) {
}

// 析构函数
Product::~Product(){
}

// Getter 实现
int Product::getId() const { return _id; }
std::string Product::getTitle() const { return _title; }
std::string Product::getDescription() const { return _description; }
double Product::getPrice() const { return _price; }
std::string Product::getStatus() const { return _status; }
int Product::getSellerId() const { return _sellerId; }

// Setter 实现
void Product::setId(int id) { _id = id; }
void Product::setTitle(const std::string& title) { _title = title; }
void Product::setDescription(const std::string& description) { _description = description; }
void Product::setPrice(double price) { _price = price; }
void Product::setStatus(const std::string& status) { _status = status; }
void Product::setSellerId(int sellerId) { _sellerId = sellerId; }

// toString 实现，格式化输出，价格保留两位小数
std::string Product::toString() const 
{
    std::ostringstream oss;
    oss << "Product [ID=" << _id
        << ", Title=" << _title
        << ", Price=￥" << std::fixed << std::setprecision(2) << _price
        << ", Status=" << _status
        << ", SellerID=" << _sellerId << "]";
    return oss.str();
}