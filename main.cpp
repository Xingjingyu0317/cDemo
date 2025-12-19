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
 * Order data structure
 */
struct Order {
    int time;
    double distance;
    bool is_priority;
};

/**
 * Daily statistics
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
 * Initialize the Courier queue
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
 * Check if the string is in date format
 */
bool isDateLine(const string& line) {
    if (line.length() < 10) return false;
    return (line.find('/') != string::npos);
}

/**
 * Convert time to minutes
 */
int parseTimeToMinutes(const string& time_str) {
    size_t dot_pos = time_str.find('.');
    if (dot_pos == string::npos) return 0;
    
    int hours = stoi(time_str.substr(0, dot_pos));
    int minutes = stoi(time_str.substr(dot_pos + 1));
    
    return hours * 60 + minutes;
}

/**
 * Parse the date and generate the output file name
 */
string parseDateToFilename(const string& date_str) {
    string day = date_str.substr(0, 2);
    string month = date_str.substr(3, 2);
    string year = date_str.substr(6, 4);
    
    return day + month + year + ".dat";
}

/**
 * Parse the order line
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
 * Find available motorcycle couriers
 */
Delivery_Rider* findAvailableMoped(deque<Delivery_Rider*>& riders, int order_time, double distance) {
    for (size_t i = 0; i < riders.size(); i++) {
        Delivery_Rider* rider = riders[i];
        Moped_Rider* moped = dynamic_cast<Moped_Rider*>(rider);
        
        if (moped && rider->isAvailableAt(order_time) && rider->canDeliver(distance)) {
            return rider;
        }
    }
    return nullptr;
}

/**
 * Find an available Courier (motorcycle or bicycle)
 */
Delivery_Rider* findAvailableRider(deque<Delivery_Rider*>& riders, int order_time, double distance) {
    for (size_t i = 0; i < riders.size(); i++) {
        Delivery_Rider* rider = riders[i];
        
        if (rider->isAvailableAt(order_time) && rider->canDeliver(distance)) {
            return rider;
        }
    }
    return nullptr;
}

/**
 * Assign orders to couriers
 */
bool assignOrder(deque<Delivery_Rider*>& riders, const Order& order, DailyStats& stats) {
    Delivery_Rider* assigned_rider = nullptr;
    
    if (order.is_priority) {
        assigned_rider = findAvailableMoped(riders, order.time, order.distance);
    } else {
        assigned_rider = findAvailableRider(riders, order.time, order.distance);
    }
    
    if (assigned_rider == nullptr) {
        stats.missed_orders++;
        return false;
    }
    
    // Calculate the delivery time and update the available time of the Courier
    double delivery_time = assigned_rider->calculateDeliveryTime(order.distance);
    int new_available_time = order.time + static_cast<int>(delivery_time);
    assigned_rider->setAvailableTime(new_available_time);
    
    // Update bicycle mileage
    Bicycle_Rider* bicycle = dynamic_cast<Bicycle_Rider*>(assigned_rider);
    if (bicycle) {
        bicycle->addMiles(order.distance * 2.0);
        stats.bicycle_deliveries++;
        stats.bicycle_money += (order.is_priority ? 3.0 : 2.0);
    } else {
        stats.moped_deliveries++;
        stats.moped_money += (order.is_priority ? 3.0 : 2.0);
    }
    
    stats.total_deliveries++;
    stats.total_money += (order.is_priority ? 3.0 : 2.0);
    
    return true;
}

/**
 * Write the daily statistics into the file
 */
void writeDailyStats(const string& filename, const DailyStats& stats) {
    ofstream output_file(filename);
    
    if (!output_file.is_open()) {
        cerr << "Error: Cannot create output file " << filename << endl;
        return;
    }
    
    output_file << "Total deliveries: " << stats.total_deliveries << endl;
    output_file << "Total money: " << stats.total_money << endl;
    output_file << "Bicycle deliveries: " << stats.bicycle_deliveries << endl;
    output_file << "Bicycle money: " << stats.bicycle_money << endl;
    output_file << "Moped deliveries: " << stats.moped_deliveries << endl;
    output_file << "Moped money: " << stats.moped_money << endl;
    output_file << "Missed orders: " << stats.missed_orders << endl;
    
    output_file.close();
    
    cout << "Output written to: " << filename << endl;
}

/**
 * Clear the queue of couriers
 */
void cleanupRiders(deque<Delivery_Rider*>& riders) {
    for (Delivery_Rider* rider : riders) {
        delete rider;
    }
    riders.clear();
}

/**
 * main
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
    DailyStats stats;
    
    string line;
    string current_date;
    string output_filename;
    
    cout << "=== Processing Orders ===" << endl << endl;
    
    while (getline(input_file, line)) {
        if (isDateLine(line)) {
            // output the data of the previous day
            if (!current_date.empty() && stats.total_deliveries > 0) {
                cout << "\n--- End of " << current_date << " ---" << endl;
                writeDailyStats(output_filename, stats);
            }
            
            // start a new day
            current_date = line;
            output_filename = parseDateToFilename(line);
            cout << "\nDate: " << current_date << endl;
            cout << "Output file: " << output_filename << endl;
            cout << "---" << endl;
            
            // Reset the status of all couriers
            for (Delivery_Rider* rider : riders) {
                rider->resetDaily();
            }
            
            // Reset the statistics
            stats = DailyStats();
            
        } else if (!line.empty()) {
            Order order = parseOrderLine(line);
            assignOrder(riders, order, stats);
        }
    }
    
    // Output the statistics of the last day
    if (!current_date.empty() && stats.total_deliveries > 0) {
        cout << "\n--- End of " << current_date << " ---" << endl;
        writeDailyStats(output_filename, stats);
    }
    
    input_file.close();
    cleanupRiders(riders);
    
    return 0;
}
