/*
delivery_rider.h
Author: Xingjingyu
Created: 15/12/2025
Updated: 19/12/2025
*/

#ifndef DELIVERY_RIDER_H
#define DELIVERY_RIDER_H

#include <string>

/**
 * The basic category of couriers
 */
class Delivery_Rider {
public:
    /**
     * constructor
     */
    Delivery_Rider(std::string rider_name, double rider_speed);
    
    /**
     * destructor
     */
    virtual ~Delivery_Rider();
    
    /**
     * Get the name of the Courier
     */
    std::string getName() const;
    
    /**
     * get speed(mph)
     */
    double getSpeed() const;
    
    /**
     * Get the next available time (minutes)
     */
    int getAvailableTime() const;
    
    /**
     * Set the next available time
     */
    void setAvailableTime(int time);
    
    /**
     * Check whether the specified time is available
     */
    bool isAvailableAt(int order_time) const;
    
    /**
     * Calculate the delivery time (in minutes
     */
    double calculateDeliveryTime(double distance) const;
    
    /**
     * Check whether it can be delivered to the specified distance
     */
    virtual bool canDeliver(double distance) const;
    
    /**
     * Reset the daily status
     */
    virtual void resetDaily();

protected:
    std::string name;
    double speed;
    int available_time;
};

#endif
