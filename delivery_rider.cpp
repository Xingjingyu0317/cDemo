/*
delivery_rider.cpp
Author: Xingjingyu
Created: 15/12/2025
Updated: 19/12/2025
*/

#include "delivery_rider.h"

/**
 * constructor
 */
Delivery_Rider::Delivery_Rider(std::string rider_name, double rider_speed) 
    : name(rider_name), speed(rider_speed), available_time(0) {
}

/**
 * destructor
 */
Delivery_Rider::~Delivery_Rider() {
}

/**
 * Get the name of the Courier
 */
std::string Delivery_Rider::getName() const {
    return name;
}

/**
 * get speed
 */
double Delivery_Rider::getSpeed() const {
    return speed;
}

/**
 * Get the next available time
 */
int Delivery_Rider::getAvailableTime() const {
    return available_time;
}

/**
 * Set the next available time
 */
void Delivery_Rider::setAvailableTime(int time) {
    available_time = time;
}

/**
 * Check whether the specified time is available
 */
bool Delivery_Rider::isAvailableAt(int order_time) const {
    return order_time >= available_time;
}

/**
 * Calculate the delivery time
 * The round-trip distance is twice that of a one-way trip
 */
double Delivery_Rider::calculateDeliveryTime(double distance) const {
    return (distance * 2.0 / speed) * 60.0;
}

/**
 * Check if it can be delivered
 * The base class can be delivered to any distance by default
 */
bool Delivery_Rider::canDeliver(double distance) const {
    return true;
}

/**
 * Reset the daily status
 */
void Delivery_Rider::resetDaily() {
    available_time = 0;
}
