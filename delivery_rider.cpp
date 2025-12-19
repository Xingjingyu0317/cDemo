#include "delivery_rider.h"

/**
 * 构造函数
 */
Delivery_Rider::Delivery_Rider(std::string rider_name, double rider_speed) 
    : name(rider_name), speed(rider_speed), available_time(0) {
}

/**
 * 虚析构函数
 */
Delivery_Rider::~Delivery_Rider() {
}

/**
 * 获取快递员姓名
 */
std::string Delivery_Rider::getName() const {
    return name;
}

/**
 * 获取速度
 */
double Delivery_Rider::getSpeed() const {
    return speed;
}

/**
 * 获取下次可用时间
 */
int Delivery_Rider::getAvailableTime() const {
    return available_time;
}

/**
 * 设置下次可用时间
 */
void Delivery_Rider::setAvailableTime(int time) {
    available_time = time;
}

/**
 * 检查指定时间是否可用
 */
bool Delivery_Rider::isAvailableAt(int order_time) const {
    return order_time >= available_time;
}

/**
 * 计算配送时间
 * 往返距离是单程的2倍
 */
double Delivery_Rider::calculateDeliveryTime(double distance) const {
    return (distance * 2.0 / speed) * 60.0;
}

/**
 * 检查是否能配送
 * 基类默认可以配送任何距离
 */
bool Delivery_Rider::canDeliver(double distance) const {
    return true;
}

/**
 * 重置每日状态
 */
void Delivery_Rider::resetDaily() {
    available_time = 0;
}
