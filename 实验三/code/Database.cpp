#include "Database.h"
#include <iostream>
#include <ctime>

// 构造函数，初始化句柄为空
Database::Database() : _db(nullptr) {}

// 析构函数，自动关闭连接
Database::~Database() 
{
    close();
}

// 初始化数据库，创建所有需要的表
bool Database::init(const std::string& dbPath) 
{
    // 强制打印路径，方便排错
    std::cout << "正在尝试打开数据库路径: " << dbPath << std::endl;

    int rc = sqlite3_open(dbPath.c_str(), &_db);
    if (rc != SQLITE_OK)
    {
        std::cerr << "无法打开数据库: " << sqlite3_errmsg(_db) << std::endl;
        if (_db) sqlite3_close(_db);
        _db = nullptr;
        return false;
    }

    // 使用更安全的 prepare 和 step，绝不使用 exec
    const char* sqls[] = 
    {
        "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY AUTOINCREMENT, username TEXT UNIQUE NOT NULL, password TEXT NOT NULL, role TEXT NOT NULL);",
        "CREATE TABLE IF NOT EXISTS products (id INTEGER PRIMARY KEY AUTOINCREMENT, title TEXT NOT NULL, description TEXT, price REAL NOT NULL, status TEXT NOT NULL, seller_id INTEGER NOT NULL);",
        "CREATE TABLE IF NOT EXISTS reservations (id INTEGER PRIMARY KEY AUTOINCREMENT, buyer_id INTEGER NOT NULL, product_id INTEGER NOT NULL, status TEXT NOT NULL, create_time TEXT NOT NULL);"
    };

    for (int i = 0; i < 3; i++)
    {
        sqlite3_stmt* stmt = nullptr;
        rc = sqlite3_prepare_v2(_db, sqls[i], -1, &stmt, nullptr);
        if (rc != SQLITE_OK) 
        {
            std::cerr << "SQL准备失败: " << sqlite3_errmsg(_db) << std::endl;
            return false;
        }

        rc = sqlite3_step(stmt);
        if (rc != SQLITE_DONE) 
        {
            std::cerr << "SQL执行失败: " << sqlite3_errmsg(_db) << std::endl;
            sqlite3_finalize(stmt);
            return false;
        }
        sqlite3_finalize(stmt);
    }

    std::cout << "[系统] 数据库初始化成功，数据表已就绪。" << std::endl;
    return true;
}

void Database::close() 
{
    if (_db) 
    {
        sqlite3_close(_db);
        _db = nullptr;
    }
}

// ------------------- 用户操作 -------------------

bool Database::addUser(const User& user) 
{
    std::string sql = "INSERT INTO users (username, password, role) VALUES (?, ?, ?);";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) 
    {
        sqlite3_bind_text(stmt, 1, user.getUsername().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, user.getPassword().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 3, user.getRole().c_str(), -1, SQLITE_TRANSIENT);

        int rc = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        return rc == SQLITE_DONE;
    }
    return false;
}

User Database::getUserByUsername(const std::string& username)
{
    std::string sql = "SELECT id, username, password, role FROM users WHERE username = ?;";
    sqlite3_stmt* stmt = nullptr;
    User user(-1, "", "", ""); // 返回一个空用户表示未找到

    if (sqlite3_prepare_v2(_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
        if (sqlite3_step(stmt) == SQLITE_ROW) 
        {
            user.setId(sqlite3_column_int(stmt, 0));
            const unsigned char* colName = sqlite3_column_text(stmt, 1);
            if (colName) user.setUsername((const char*)colName);

            const unsigned char* colPass = sqlite3_column_text(stmt, 2);
            if (colPass) user.setPassword((const char*)colPass);

            const unsigned char* colRole = sqlite3_column_text(stmt, 3);
            if (colRole) user.setRole((const char*)colRole);
        }
    }
    if (stmt)
    {
        sqlite3_finalize(stmt);
    }
    return user;
}

bool Database::checkUserExists(const std::string& username)
{
    std::string sql = "SELECT id FROM users WHERE username = ?;";
    sqlite3_stmt* stmt = nullptr;
    bool exists = false;
    if (sqlite3_prepare_v2(_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) 
    {
        sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            exists = true;
        }
    }
    sqlite3_finalize(stmt);
    return exists;
}

// ------------------- 商品操作 -------------------

bool Database::addProduct(const Product& product)
{
    std::string sql = "INSERT INTO products (title, description, price, status, seller_id) VALUES (?, ?, ?, ?, ?);";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_text(stmt, 1, product.getTitle().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, product.getDescription().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_double(stmt, 3, product.getPrice());
        sqlite3_bind_text(stmt, 4, product.getStatus().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 5, product.getSellerId());

        int rc = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        return rc == SQLITE_DONE;
    }
    return false;
}

Product Database::getProductById(int id)
{
    std::string sql = "SELECT id, title, description, price, status, seller_id FROM products WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;
    Product p(-1, "", "", 0.0, "", -1);

    if (sqlite3_prepare_v2(_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_int(stmt, 1, id);
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            p.setId(sqlite3_column_int(stmt, 0));
            p.setTitle((const char*)sqlite3_column_text(stmt, 1));
            p.setDescription((const char*)sqlite3_column_text(stmt, 2));
            p.setPrice(sqlite3_column_double(stmt, 3));
            p.setStatus((const char*)sqlite3_column_text(stmt, 4));
            p.setSellerId(sqlite3_column_int(stmt, 5));
        }
    }
    sqlite3_finalize(stmt);
    return p;
}

std::vector<Product> Database::getOnSaleProducts() 
{
    std::vector<Product> list;
    std::string sql = "SELECT id, title, description, price, status, seller_id FROM products WHERE status = 'on_sale';";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) 
    {
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            const unsigned char* colTitle = sqlite3_column_text(stmt, 1);
            std::string title = colTitle ? (const char*)colTitle : "";

            const unsigned char* colDesc = sqlite3_column_text(stmt, 2);
            std::string desc = colDesc ? (const char*)colDesc : "";

            const unsigned char* colStatus = sqlite3_column_text(stmt, 4);
            std::string status = colStatus ? (const char*)colStatus : "";

            Product p(
                sqlite3_column_int(stmt, 0),
                title,
                desc,
                sqlite3_column_double(stmt, 3),
                status,
                sqlite3_column_int(stmt, 5)
            );
            list.push_back(p);
        }
    }
    if (stmt)
    {
        sqlite3_finalize(stmt);
    }
    return list;
}

std::vector<Product> Database::getProductsBySeller(int sellerId) 
{
    std::vector<Product> list;
    std::string sql = "SELECT id, title, description, price, status, seller_id FROM products WHERE seller_id = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_int(stmt, 1, sellerId);
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            Product p(
                sqlite3_column_int(stmt, 0),
                (const char*)sqlite3_column_text(stmt, 1),
                (const char*)sqlite3_column_text(stmt, 2),
                sqlite3_column_double(stmt, 3),
                (const char*)sqlite3_column_text(stmt, 4),
                sqlite3_column_int(stmt, 5)
            );
            list.push_back(p);
        }
    }
    sqlite3_finalize(stmt);
    return list;
}

bool Database::updateProductStatus(int productId, const std::string& newStatus) 
{
    std::string sql = "UPDATE products SET status = ? WHERE id = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) 
    {
        sqlite3_bind_text(stmt, 1, newStatus.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 2, productId);

        int rc = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        return rc == SQLITE_DONE;
    }
    return false;
}

std::vector<Product> Database::searchProducts(const std::string& keyword, 
    double minPrice, double maxPrice)
{
    std::vector<Product> list;
    // 基础 SQL，只查在售商品
    std::string sql = "SELECT id, title, description, price, status, seller_id FROM products WHERE status = 'on_sale'";

    // 动态拼接条件
    if (!keyword.empty())
    {
        sql += " AND title LIKE '%' || ? || '%'"; // 模糊查询
    }
    if (minPrice > 0) 
    {
        sql += " AND price >= ?";
    }
    if (maxPrice > 0) 
    {
        sql += " AND price <= ?";
    }

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        int paramIndex = 1;
        if (!keyword.empty()) 
        {
            sqlite3_bind_text(stmt, paramIndex++, keyword.c_str(), -1, SQLITE_TRANSIENT);
        }
        if (minPrice > 0) 
        {
            sqlite3_bind_double(stmt, paramIndex++, minPrice);
        }
        if (maxPrice > 0) 
        {
            sqlite3_bind_double(stmt, paramIndex++, maxPrice);
        }

        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            const unsigned char* colTitle = sqlite3_column_text(stmt, 1);
            std::string title = colTitle ? (const char*)colTitle : "";
            const unsigned char* colDesc = sqlite3_column_text(stmt, 2);
            std::string desc = colDesc ? (const char*)colDesc : "";
            const unsigned char* colStatus = sqlite3_column_text(stmt, 4);
            std::string status = colStatus ? (const char*)colStatus : "";
            Product p(sqlite3_column_int(stmt, 0), title, desc, sqlite3_column_double(stmt, 3), 
                status, sqlite3_column_int(stmt, 5));
            list.push_back(p);
        }
    }
    if (stmt) sqlite3_finalize(stmt);
    return list;
}

bool Database::updateProductPrice(int productId, double newPrice)
{
    std::string sql = "UPDATE products SET price = ? WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_double(stmt, 1, newPrice);
        sqlite3_bind_int(stmt, 2, productId);
        int rc = sqlite3_step(stmt);
        if (stmt) sqlite3_finalize(stmt);
        return rc == SQLITE_DONE;
    }
    return false;
}

int Database::getTotalSalesCount(int sellerId)
{
    std::string sql = "SELECT COUNT(*) FROM products WHERE seller_id = ? AND status = 'sold';";
    sqlite3_stmt* stmt = nullptr;
    int count = 0;
    if (sqlite3_prepare_v2(_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) 
    {
        sqlite3_bind_int(stmt, 1, sellerId);
        if (sqlite3_step(stmt) == SQLITE_ROW) 
        {
            count = sqlite3_column_int(stmt, 0);
        }
    }
    if (stmt) sqlite3_finalize(stmt);
    return count;
}

// ------------------- 预约操作 -------------------

bool Database::addReservation(const Reservation& reservation)
{
    std::string sql = "INSERT INTO reservations (buyer_id, product_id, status, create_time) VALUES (?, ?, ?, ?);";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_int(stmt, 1, reservation.getBuyerId());
        sqlite3_bind_int(stmt, 2, reservation.getProductId());
        sqlite3_bind_text(stmt, 3, reservation.getStatus().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 4, reservation.getCreateTime().c_str(), -1, SQLITE_TRANSIENT);

        int rc = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        return rc == SQLITE_DONE;
    }
    return false;
}

std::vector<Reservation> Database::getReservationsByBuyer(int buyerId)
{
    std::vector<Reservation> list;
    std::string sql = "SELECT id, buyer_id, product_id, status, create_time FROM reservations WHERE buyer_id = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) 
    {
        sqlite3_bind_int(stmt, 1, buyerId);
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            Reservation r(
                sqlite3_column_int(stmt, 0),
                sqlite3_column_int(stmt, 1),
                sqlite3_column_int(stmt, 2),
                (const char*)sqlite3_column_text(stmt, 3),
                (const char*)sqlite3_column_text(stmt, 4)
            );
            list.push_back(r);
        }
    }
    sqlite3_finalize(stmt);
    return list;
}

// 获取所有待审核的商品
std::vector<Product> Database::getPendingProducts() 
{
    std::vector<Product> list;
    std::string sql = "SELECT id, title, description, price, status, seller_id FROM products WHERE status = 'pending';";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) 
    {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const unsigned char* colTitle = sqlite3_column_text(stmt, 1);
            std::string title = colTitle ? (const char*)colTitle : "";
            const unsigned char* colDesc = sqlite3_column_text(stmt, 2);
            std::string desc = colDesc ? (const char*)colDesc : "";
            const unsigned char* colStatus = sqlite3_column_text(stmt, 4);
            std::string status = colStatus ? (const char*)colStatus : "";

            Product p(
                sqlite3_column_int(stmt, 0), title, desc,
                sqlite3_column_double(stmt, 3), status, sqlite3_column_int(stmt, 5)
            );
            list.push_back(p);
        }
    }
    if (stmt) sqlite3_finalize(stmt);
    return list;
}

// 强制下架商品（直接改为 banned 状态）
bool Database::banProduct(int productId)
{
    return updateProductStatus(productId, "banned");
}

// 更新预约记录状态 (解决之前退款没改记录的问题)
bool Database::updateReservationStatus(int reservationId, const std::string& newStatus)
{
    std::string sql = "UPDATE reservations SET status = ? WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_text(stmt, 1, newStatus.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 2, reservationId);
        int rc = sqlite3_step(stmt);
        if (stmt) sqlite3_finalize(stmt);
        return rc == SQLITE_DONE;
    }
    return false;
}

// 获取卖家名下的待确认预约
std::vector<Reservation> Database::getPendingReservationsForSeller(int sellerId)
{
    std::vector<Reservation> list;
    // 联合查询：商品属于该卖家，且预约状态为 pending (待确认)
    std::string sql = "SELECT r.id, r.buyer_id, r.product_id, r.status, r.create_time "
        "FROM reservations r JOIN products p ON r.product_id = p.id "
        "WHERE p.seller_id = ? AND r.status = 'pending';";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(_db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) 
    {
        sqlite3_bind_int(stmt, 1, sellerId);
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            const unsigned char* colStatus = sqlite3_column_text(stmt, 3);
            std::string status = colStatus ? (const char*)colStatus : "";
            const unsigned char* colTime = sqlite3_column_text(stmt, 4);
            std::string time = colTime ? (const char*)colTime : "";

            Reservation r(
                sqlite3_column_int(stmt, 0),
                sqlite3_column_int(stmt, 1),
                sqlite3_column_int(stmt, 2),
                status, time
            );
            list.push_back(r);
        }
    }
    if (stmt) sqlite3_finalize(stmt);
    return list;
}