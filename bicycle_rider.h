#ifndef BICYCLE_RIDER_H
#define BICYCLE_RIDER_H

#include "delivery_rider.h"

/**
 * 自行车快递员类
 * 有距离限制和每日里程限制
 */
class Bicycle_Rider : public Delivery_Rider {
public:
    /**
     * 构造函数
     */
    Bicycle_Rider(std::string rider_name, double rider_speed, double max_miles);
    
    /**
     * 析构函数
     */
    ~Bicycle_Rider();
    
    /**
     * 检查是否能配送指定距离
     * 自行车单程不能超过2英里,且不能超过每日里程限制
     */
    bool canDeliver(double distance) const override;
    
    /**
     * 累加行驶里程(往返)
     */
    void addMiles(double miles);
    
    /**
     * 获取当前已行驶里程
     */
    double getCurrentMiles() const;
    
    /**
     * 获取最大每日里程
     */
    double getMaxMiles() const;
    
    /**
     * 重置每日状态
     */
    void resetDaily() override;

private:
    double max_daily_miles;
    double current_miles;
};

#endif
