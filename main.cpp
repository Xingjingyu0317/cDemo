#include <iostream>
#include "delivery_rider.h"
#include "moped_rider.h"

/**
 * test main
 */
int main(int argc, char* argv[]) {
    Moped_Rider anne("Anne", 32.0);
    
    std::cout << "Rider: " << anne.getName() << std::endl;
    std::cout << "Speed: " << anne.getSpeed() << " mph" << std::endl;
    std::cout << "Can deliver 5 miles: " << (anne.canDeliver(5.0) ? "Yes" : "No") << std::endl;
    
    double time = anne.calculateDeliveryTime(3.0);
    std::cout << "Delivery time for 3 miles: " << time << " minutes" << std::endl;
    
    return 0;
}
