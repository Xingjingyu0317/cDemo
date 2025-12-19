#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <deque>
#include "delivery_rider.h"
#include "moped_rider.h"
#include "bicycle_rider.h"

using namespace std;

/**
 * 订单数据结构
 */
struct Order {
    int time;
    double distance;
    bool is_priority;
};

/**
 * 每日统计数据
 */
struct DailyStats {
    int total_deliveries;
    int bicycle_deliveries;
    int moped_deliveries;
    int missed_orders;
    double total_money;
    double bicycle_money;
    double moped_money;
    
    DailyStats() : total_deliveries(0), bicycle_deliveries(0), 
        moped_deliveries(0), missed_orders(0),
        total_money(0.0), bicycle_money(0.0), moped_money(0.0) {}
};

/**
 * 初始化快递员队列
 */
deque<Delivery_Rider*> initializeRiders() {
    deque<Delivery_Rider*> riders;
    
    riders.push_back(new Moped_Rider("Anne", 32.0));
    riders.push_back(new Moped_Rider("Jim", 28.0));
    riders.push_back(new Bicycle_Rider("Sue", 4.0, 23.0));
    riders.push_back(new Bicycle_Rider("Bill", 5.0, 17.0));
    riders.push_back(new Moped_Rider("James", 25.0));
    riders.push_back(new Moped_Rider("Amy", 24.0));
    riders.push_back(new Moped_Rider("Bob", 27.0));
    riders.push_back(new Bicycle_Rider("Steve", 3.0, 21.0));
    
    return riders;
}

/**
 * 清理快递员队列
 */
void cleanupRiders(deque<Delivery_Rider*>& riders) {
    for (Delivery_Rider* rider : riders) {
        delete rider;
    }
    riders.clear();
}

/**
 * 主程序
 */
int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "Usage: " << argv[0] << " <input_file>" << endl;
        return 1;
    }
    
    ifstream input_file(argv[1]);
    if (!input_file.is_open()) {
        cerr << "Error: Cannot open file " << argv[1] << endl;
        return 1;
    }
    
    deque<Delivery_Rider*> riders = initializeRiders();
    
    cout << "Initialized " << riders.size() << " riders:" << endl;
    for (Delivery_Rider* rider : riders) {
        cout << "  " << rider->getName() 
             << " (Speed: " << rider->getSpeed() << " mph)" << endl;
    }
    
    // 测试读取
    string line;
    int line_count = 0;
    while (getline(input_file, line) && line_count < 5) {
        cout << "Read: " << line << endl;
        line_count++;
    }
    
    input_file.close();
    cleanupRiders(riders);
    
    return 0;
}
