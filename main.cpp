#include <iostream>
#include "delivery_rider.h"

/**
 * test main
 */
int main(int argc, char* argv[]) {
    Delivery_Rider test_rider("Test", 30.0);
    
    std::cout << "Rider: " << test_rider.getName() << std::endl;
    std::cout << "Speed: " << test_rider.getSpeed() << " mph" << std::endl;
    
    double time = test_rider.calculateDeliveryTime(3.0);
    std::cout << "Delivery time for 3 miles: " << time << " minutes" << std::endl;
    
    return 0;
}
