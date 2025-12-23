/*
moped_rider.h
Author: Xingjingyu
Created: 16/12/2025
Updated: 19/12/2025
*/

#ifndef MOPED_RIDER_H
#define MOPED_RIDER_H

#include "delivery_rider.h"

/**
 * Motorcycle Courier category
 */
class Moped_Rider : public Delivery_Rider {
public:
    /**
     * constructor
     */
    Moped_Rider(std::string rider_name, double rider_speed);
    
    /**
     * destructor
     */
    ~Moped_Rider();
    
    /**
     * Check whether it can be delivered to the specified distance
     * Motorcycles have no distance limit
     */
    bool canDeliver(double distance) const override;
};

#endif
