#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "delivery_rider.h"
#include "moped_rider.h"
#include "bicycle_rider.h"

/**
 * 快递员基本信息测试(姓名、速度、时间)
 */
TEST_CASE("Delivery_Rider basic functions", "[delivery_rider]") {
    Delivery_Rider* rider = new Moped_Rider("Test", 30.0);
    
    SECTION("Name and speed") {
        REQUIRE(rider->getName() == "Test");
        REQUIRE(rider->getSpeed() == 30.0);
    }
    
    SECTION("Available time") {
        REQUIRE(rider->getAvailableTime() == 0);
        rider->setAvailableTime(100);
        REQUIRE(rider->getAvailableTime() == 100);
    }
    
    SECTION("Time calculation") {
        double time = rider->calculateDeliveryTime(3.0);
        REQUIRE(time == Approx(12.0));
    }
    
    delete rider;
}

/**
 * 摩托车快递员测试(可以送任何距离)
 */
TEST_CASE("Moped_Rider functions", "[moped_rider]") {
    Moped_Rider moped("Anne", 32.0);
    
    SECTION("Can deliver any distance") {
        REQUIRE(moped.canDeliver(1.0) == true);
        REQUIRE(moped.canDeliver(5.0) == true);
        REQUIRE(moped.canDeliver(10.0) == true);
    }
}

/**
 * 自行车距离限制测试(超过2英里不能送)
 */
TEST_CASE("Bicycle_Rider distance limit", "[bicycle_rider]") {
    Bicycle_Rider bike("Sue", 4.0, 23.0);
    
    SECTION("2 mile distance limit") {
        REQUIRE(bike.canDeliver(1.5) == true);
        REQUIRE(bike.canDeliver(2.0) == true);
        REQUIRE(bike.canDeliver(2.5) == false);
        REQUIRE(bike.canDeliver(3.0) == false);
    }
}

/**
 * 自行车每日里程测试(累计里程和每日限制)
 */
TEST_CASE("Bicycle_Rider mileage tracking", "[bicycle_rider]") {
    Bicycle_Rider bike("Sue", 4.0, 23.0);
    
    SECTION("Mileage accumulation") {
        REQUIRE(bike.getCurrentMiles() == Approx(0.0));
        
        bike.addMiles(10.0);
        REQUIRE(bike.getCurrentMiles() == Approx(10.0));
        
        bike.addMiles(10.0);
        REQUIRE(bike.getCurrentMiles() == Approx(20.0));
    }
    
    SECTION("Daily limit check") {
        bike.addMiles(20.0);
        REQUIRE(bike.canDeliver(1.5) == true);
        
        bike.addMiles(5.0);
        REQUIRE(bike.canDeliver(0.5) == false);
    }
    
    SECTION("Daily reset") {
        bike.addMiles(20.0);
        bike.resetDaily();
        REQUIRE(bike.getCurrentMiles() == Approx(0.0));
        REQUIRE(bike.canDeliver(1.5) == true);
    }
}

/**
 * 快递员接单时间测试
 */
TEST_CASE("Rider availability", "[availability]") {
    Moped_Rider rider("Test", 30.0);
    
    SECTION("Initially available") {
        REQUIRE(rider.isAvailableAt(0) == true);
        REQUIRE(rider.isAvailableAt(100) == true);
    }
    
    SECTION("Busy until specific time") {
        rider.setAvailableTime(500);
        REQUIRE(rider.isAvailableAt(400) == false);
        REQUIRE(rider.isAvailableAt(500) == true);
        REQUIRE(rider.isAvailableAt(600) == true);
    }
}
