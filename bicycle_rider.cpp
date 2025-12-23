/*
bicycle_rider.cpp
Author: Xingjingyu
Created: 16/12/2025
Updated: 19/12/2025
*/

#include "bicycle_rider.h"

/**
 * constructor
 */
Bicycle_Rider::Bicycle_Rider(std::string rider_name, double rider_speed, double max_miles) 
    : Delivery_Rider(rider_name, rider_speed), 
      max_daily_miles(max_miles), 
      current_miles(0.0) {
}

/**
 * destructor
 */
Bicycle_Rider::~Bicycle_Rider() {
}

/**
 * Check if it can be delivered
 */
bool Bicycle_Rider::canDeliver(double distance) const {
    // The one-way distance cannot exceed 2 miles
    if (distance > 2.0) {
        return false;
    }
    
    // Round-trip mileage cannot result in exceeding the daily limit
    double round_trip = distance * 2.0;
    if (current_miles + round_trip > max_daily_miles) {
        return false;
    }
    
    return true;
}

/**
 * Accumulate the mileage driven
 */
void Bicycle_Rider::addMiles(double miles) {
    current_miles += miles;
}

/**
 * Get the current mileage
 */
double Bicycle_Rider::getCurrentMiles() const {
    return current_miles;
}

/**
 * Get the maximum mileage
 */
double Bicycle_Rider::getMaxMiles() const {
    return max_daily_miles;
}

/**
 * Reset the daily status
 */
void Bicycle_Rider::resetDaily() {
    Delivery_Rider::resetDaily();
    current_miles = 0.0;
}
