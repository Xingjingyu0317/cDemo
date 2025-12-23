/*
moped_rider.cpp
Author: Xingjingyu
Created: 16/12/2025
Updated: 19/12/2025
*/

#include "moped_rider.h"

/**
 * constructor
 */
Moped_Rider::Moped_Rider(std::string rider_name, double rider_speed) 
    : Delivery_Rider(rider_name, rider_speed) {
}

/**
 * destructor
 */
Moped_Rider::~Moped_Rider() {
}

/**
 * Check if it can be delivered
 * Motorcycles can be delivered over any distance
 */
bool Moped_Rider::canDeliver(double distance) const {
    return true;
}
