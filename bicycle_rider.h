/*
bicycle_rider.h
Author: Xingjingyu
Created: 16/12/2025
Updated: 19/12/2025
*/

#ifndef BICYCLE_RIDER_H
#define BICYCLE_RIDER_H

#include "delivery_rider.h"

/**
 * Bicycle Courier category
 * There are distance restrictions and daily mileage limits
 */
class Bicycle_Rider : public Delivery_Rider {
public:
    /**
     * constructor
     */
    Bicycle_Rider(std::string rider_name, double rider_speed, double max_miles);
    
    /**
     * destructor
     */
    ~Bicycle_Rider();
    
    /**
     * Check whether it can be delivered to the specified distance
     * Bicycles cannot travel more than 2 miles one way or exceed the daily mileage limit
     */
    bool canDeliver(double distance) const override;
    
    /**
     * Cumulative mileage (round trip)
     */
    void addMiles(double miles);
    
    /**
     * Get the current mileage driven
     */
    double getCurrentMiles() const;
    
    /**
     * Get the maximum daily mileage
     */
    double getMaxMiles() const;
    
    /**
     * Reset the daily status
     */
    void resetDaily() override;

private:
    double max_daily_miles;
    double current_miles;
};

#endif
