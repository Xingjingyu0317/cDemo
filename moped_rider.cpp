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
