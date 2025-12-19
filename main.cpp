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
 * 检查字符串是不是日期格式
 */
bool isDateLine(const string& line) {
    if (line.length() < 10) return false;
    return (line.find('/') != string::npos);
}

/**
 * 将时间转换为分钟
 */
int parseTimeToMinutes(const string& time_str) {
    size_t dot_pos = time_str.find('.');
    if (dot_pos == string::npos) return 0;
    
    int hours = stoi(time_str.substr(0, dot_pos));
    int minutes = stoi(time_str.substr(dot_pos + 1));
    
    return hours * 60 + minutes;
}

/**
 * 解析日期并生成输出文件名
 */
string parseDateToFilename(const string& date_str) {
    string day = date_str.substr(0, 2);
    string month = date_str.substr(3, 2);
    string year = date_str.substr(6, 4);
    
    return day + month + year + ".dat";
}

/**
 * 解析订单行
 */
Order parseOrderLine(const string& line) {
    Order order;
    
    size_t first_colon = line.find(':');
    size_t second_colon = line.find(':', first_colon + 1);
    
    if (first_colon == string::npos || second_colon == string::npos) {
        order.time = 0;
        order.distance = 0.0;
        order.is_priority = false;
        return order;
    }
    
    string time_str = line.substr(0, first_colon);
    string distance_str = line.substr(first_colon + 1, second_colon - first_colon - 1);
    string type_str = line.substr(second_colon + 1);
    
    order.time = parseTimeToMinutes(time_str);
    order.distance = stod(distance_str);
    order.is_priority = (type_str.find("Priority") != string::npos);
    
    return order;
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
    
    // 测试解析功能
    string line;
    int line_count = 0;
    
    cout << "=== Testing Parsing Functions ===" << endl << endl;
    
    while (getline(input_file, line) && line_count < 10) {
        if (isDateLine(line)) {
            string filename = parseDateToFilename(line);
            cout << "Date: " << line << " -> Output file: " << filename << endl;
        } else if (!line.empty()) {
            Order order = parseOrderLine(line);
            cout << "Order: Time=" << order.time << "min, Distance=" 
                 << order.distance << "mi, Priority=" 
                 << (order.is_priority ? "Yes" : "No") << endl;
        }
        line_count++;
    }
    
    input_file.close();
    cleanupRiders(riders);
    
    return 0;
}
