#include "Reservation.h"

Reservation::Reservation() : _id(0), _buyerId(0), _productId(0), _status("valid"), _createTime("") {
}

Reservation::Reservation(int id, int buyerId, int productId, const std::string& status, const std::string& createTime)
    : _id(id), _buyerId(buyerId), _productId(productId), _status(status), _createTime(createTime){
}

Reservation::~Reservation() {
}

// Getter 实现
int Reservation::getId() const { return _id; }
int Reservation::getBuyerId() const { return _buyerId; }
int Reservation::getProductId() const { return _productId; }
std::string Reservation::getStatus() const { return _status; }
std::string Reservation::getCreateTime() const { return _createTime; }

// Setter 实现
void Reservation::setId(int id) { _id = id; }
void Reservation::setBuyerId(int buyerId) { _buyerId = buyerId; }
void Reservation::setProductId(int productId) { _productId = productId; }
void Reservation::setStatus(const std::string& status) { _status = status; }
void Reservation::setCreateTime(const std::string& createTime) { _createTime = createTime; }

std::string Reservation::toString() const
{
    return "Reservation [ID=" + std::to_string(_id) +
        ", BuyerID=" + std::to_string(_buyerId) +
        ", ProductID=" + std::to_string(_productId) +
        ", Status=" + _status +
        ", Time=" + _createTime + "]";
}