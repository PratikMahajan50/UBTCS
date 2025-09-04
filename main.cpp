#include "redfish_system_info.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <ctime>

using namespace RedfishSystemInfo;

void printHeader() {
    std::cout << "================================================" << std::endl;
    std::cout << "    REDFISH SYSTEM INFORMATION COLLECTOR" << std::endl;
    std::cout << "    Embedded System - Linux Platform" << std::endl;
    std::cout << "    Version: 1.0.0" << std::endl;
    std::cout << "================================================" << std::endl;
}

void printTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto tm = *std::localtime(&time_t);
    
    std::cout << "\nCollection Time: " 
              << std::put_time(&tm, "%Y-%m-%d %H:%M:%S") << std::endl;
}

int main() {
    printHeader();
    printTimestamp();
    
    // Create system information collector
    SystemInfoCollector collector;
    
    std::cout << "\nCollecting system information..." << std::endl;
    
    // Collect all system information
    bool success = true;
    
    if (!collector.collectSystemInformation()) {
        std::cerr << "Failed to collect basic system information!" << std::endl;
        success = false;
    }
    
    if (!collector.collectNetworkInterfaces()) {
        std::cerr << "Failed to collect network interface information!" << std::endl;
        success = false;
    }
    
    if (!collector.collectMemoryModules()) {
        std::cerr << "Failed to collect memory module information!" << std::endl;
        success = false;
    }
    
    if (!collector.collectStorageDrives()) {
        std::cerr << "Failed to collect storage drive information!" << std::endl;
        success = false;
    }
    
    if (!success) {
        std::cerr << "\nSome information collection failed, but displaying available data..." << std::endl;
    }
    
    // Display all collected information
    collector.displayAllInformation();
    
    std::cout << "\n================================================" << std::endl;
    std::cout << "    INFORMATION COLLECTION COMPLETE" << std::endl;
    std::cout << "================================================" << std::endl;
    
    return success ? 0 : 1;
}