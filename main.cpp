#include <iostream>
#include "delivery_rider.h"
#include "moped_rider.h"
#include "bicycle_rider.h"

/**
 * test main
 */
int main(int argc, char* argv[]) {
    // 测试自行车快递员Sue (速度4mph, 最大23英里)
    Bicycle_Rider sue("Sue", 4.0, 23.0);
    
    std::cout << "Rider: " << sue.getName() << std::endl;
    std::cout << "Speed: " << sue.getSpeed() << " mph" << std::endl;
    std::cout << "Max daily miles: " << sue.getMaxMiles() << std::endl;
    
    // 测试距离限制
    std::cout << "\n--- Testing distance limit ---" << std::endl;
    std::cout << "Can deliver 1.5 miles: " << (sue.canDeliver(1.5) ? "Yes" : "No") << std::endl;
    std::cout << "Can deliver 2.5 miles: " << (sue.canDeliver(2.5) ? "Yes" : "No") << std::endl;
    
    // 测试里程累计
    std::cout << "\n--- Testing mileage limit ---" << std::endl;
    sue.addMiles(10.0);
    std::cout << "After 10 miles, current: " << sue.getCurrentMiles() << std::endl;
    std::cout << "Can deliver 1.5 miles: " << (sue.canDeliver(1.5) ? "Yes" : "No") << std::endl;
    
    sue.addMiles(10.0);
    std::cout << "After 20 miles total, current: " << sue.getCurrentMiles() << std::endl;
    std::cout << "Can deliver 1.5 miles: " << (sue.canDeliver(1.5) ? "Yes" : "No") << std::endl;
    
    // 测试重置
    std::cout << "\n--- Testing reset ---" << std::endl;
    sue.resetDaily();
    std::cout << "After reset, current miles: " << sue.getCurrentMiles() << std::endl;
    std::cout << "Can deliver 1.5 miles: " << (sue.canDeliver(1.5) ? "Yes" : "No") << std::endl;
    
    return 0;
}
