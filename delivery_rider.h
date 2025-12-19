#ifndef DELIVERY_RIDER_H
#define DELIVERY_RIDER_H

#include <string>

/**
 * 快递员基类
 */
class Delivery_Rider {
public:
    /**
     * 构造函数
     */
    Delivery_Rider(std::string rider_name, double rider_speed);
    
    /**
     * 虚析构函数
     */
    virtual ~Delivery_Rider();
    
    /**
     * 获取快递员姓名
     */
    std::string getName() const;
    
    /**
     * 获取速度(mph)
     */
    double getSpeed() const;
    
    /**
     * 获取下次可用时间(分钟)
     */
    int getAvailableTime() const;
    
    /**
     * 设置下次可用时间
     */
    void setAvailableTime(int time);
    
    /**
     * 检查指定时间是否可用
     * 返回true表示可以接单
     */
    bool isAvailableAt(int order_time) const;
    
    /**
     * 计算配送时间(分钟)
     * 返回往返所需时间
     */
    double calculateDeliveryTime(double distance) const;
    
    /**
     * 检查是否能配送指定距离
     */
    virtual bool canDeliver(double distance) const;
    
    /**
     * 重置每日状态
     */
    virtual void resetDaily();

protected:
    std::string name;
    double speed;
    int available_time;
};

#endif
