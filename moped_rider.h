#ifndef MOPED_RIDER_H
#define MOPED_RIDER_H

#include "delivery_rider.h"

/**
 * 摩托车快递员类
 */
class Moped_Rider : public Delivery_Rider {
public:
    /**
     * 构造函数
     */
    Moped_Rider(std::string rider_name, double rider_speed);
    
    /**
     * 析构函数
     */
    ~Moped_Rider();
    
    /**
     * 检查是否能配送指定距离
     * 摩托车没有距离限制
     */
    bool canDeliver(double distance) const override;
};

#endif
