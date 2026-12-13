#ifndef RESERVATION_H
#define RESERVATION_H

#include <string>

// 预约记录实体类，对应数据库中的 reservations 表
class Reservation 
{
private:
    int _id;                // 预约记录唯一ID
    int _buyerId;           // 发起预约的买家ID
    int _productId;         // 被预约的商品ID
    std::string _status;    // 状态：有效(valid)/已取消(cancelled)/已完成(completed)
    std::string _createTime; // 创建时间，格式 "YYYY-MM-DD HH:MM:SS"

public:
    Reservation();
    Reservation(int id, int buyerId, int productId, const std::string& status, 
        const std::string& createTime);
    ~Reservation();

    // Getter
    int getId() const;
    int getBuyerId() const;
    int getProductId() const;
    std::string getStatus() const;
    std::string getCreateTime() const;

    // Setter
    void setId(int id);
    void setBuyerId(int buyerId);
    void setProductId(int productId);
    void setStatus(const std::string& status);
    void setCreateTime(const std::string& createTime);

    std::string toString() const;
};

#endif // RESERVATION_Hgma once