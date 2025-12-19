#include "moped_rider.h"

/**
 * 构造函数
 */
Moped_Rider::Moped_Rider(std::string rider_name, double rider_speed) 
    : Delivery_Rider(rider_name, rider_speed) {
}

/**
 * 析构函数
 */
Moped_Rider::~Moped_Rider() {
}

/**
 * 检查是否能配送
 * 摩托车可以配送任何距离
 */
bool Moped_Rider::canDeliver(double distance) const {
    return true;
}
