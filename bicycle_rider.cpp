#include "bicycle_rider.h"

/**
 * 构造函数
 */
Bicycle_Rider::Bicycle_Rider(std::string rider_name, double rider_speed, double max_miles) 
    : Delivery_Rider(rider_name, rider_speed), 
      max_daily_miles(max_miles), 
      current_miles(0.0) {
}

/**
 * 析构函数
 */
Bicycle_Rider::~Bicycle_Rider() {
}

/**
 * 检查是否能配送
 */
bool Bicycle_Rider::canDeliver(double distance) const {
    // 单程距离不能超过2英里
    if (distance > 2.0) {
        return false;
    }
    
    // 往返里程不能导致超过每日限制
    double round_trip = distance * 2.0;
    if (current_miles + round_trip > max_daily_miles) {
        return false;
    }
    
    return true;
}

/**
 * 累加行驶里程
 */
void Bicycle_Rider::addMiles(double miles) {
    current_miles += miles;
}

/**
 * 获取当前里程
 */
double Bicycle_Rider::getCurrentMiles() const {
    return current_miles;
}

/**
 * 获取最大里程
 */
double Bicycle_Rider::getMaxMiles() const {
    return max_daily_miles;
}

/**
 * 重置每日状态
 */
void Bicycle_Rider::resetDaily() {
    Delivery_Rider::resetDaily();
    current_miles = 0.0;
}
