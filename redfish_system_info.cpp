#include "redfish_system_info.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <sys/utsname.h>
#include <sys/sysinfo.h>
#include <unistd.h>
#include <cstdlib>
#include <regex>

namespace RedfishSystemInfo {

    SystemInfoCollector::SystemInfoCollector() {
        // Initialize with default values
        systemInfo = SystemInfo{};
    }

    SystemInfoCollector::~SystemInfoCollector() {
        // Cleanup if needed
    }

    std::string SystemInfoCollector::readFileContent(const std::string& filePath) {
        std::ifstream file(filePath);
        if (!file.is_open()) {
            return "";
        }
        
        std::string content((std::istreambuf_iterator<char>(file)),
                           std::istreambuf_iterator<char>());
        file.close();
        return content;
    }

    std::string SystemInfoCollector::executeCommand(const std::string& command) {
        std::string result;
        FILE* pipe = popen(command.c_str(), "r");
        if (!pipe) {
            return "";
        }
        
        char buffer[128];
        while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
            result += buffer;
        }
        pclose(pipe);
        return result;
    }

    std::string SystemInfoCollector::trimString(const std::string& str) {
        size_t first = str.find_first_not_of(' ');
        if (first == std::string::npos) {
            return "";
        }
        size_t last = str.find_last_not_of(' ');
        return str.substr(first, (last - first + 1));
    }

    std::vector<std::string> SystemInfoCollector::splitString(const std::string& str, char delimiter) {
        std::vector<std::string> tokens;
        std::stringstream ss(str);
        std::string token;
        while (std::getline(ss, token, delimiter)) {
            tokens.push_back(trimString(token));
        }
        return tokens;
    }

    uint64_t SystemInfoCollector::parseMemorySize(const std::string& sizeStr) {
        std::regex sizeRegex(R"((\d+)\s*([KMGT]?B?))", std::regex_constants::icase);
        std::smatch match;
        
        if (std::regex_search(sizeStr, match, sizeRegex)) {
            uint64_t value = std::stoull(match[1].str());
            std::string unit = match[2].str();
            std::transform(unit.begin(), unit.end(), unit.begin(), ::toupper);
            
            if (unit == "KB" || unit == "K") {
                return value * 1024;
            } else if (unit == "MB" || unit == "M") {
                return value * 1024 * 1024;
            } else if (unit == "GB" || unit == "G") {
                return value * 1024 * 1024 * 1024;
            } else if (unit == "TB" || unit == "T") {
                return value * 1024ULL * 1024 * 1024 * 1024;
            } else {
                return value; // Assume bytes
            }
        }
        return 0;
    }

    bool SystemInfoCollector::collectSystemInformation() {
        try {
            // Basic system identification
            systemInfo.Id = "1";
            systemInfo.Name = "System";
            systemInfo.Description = "Computer System";
            
            // Get hostname
            char hostname[256];
            if (gethostname(hostname, sizeof(hostname)) == 0) {
                systemInfo.HostName = hostname;
            }
            
            // Get system information using uname
            struct utsname uts;
            if (uname(&uts) == 0) {
                systemInfo.OSType = uts.sysname;
                systemInfo.OSName = uts.sysname;
                systemInfo.OSVersion = uts.version;
                systemInfo.KernelVersion = uts.release;
            }
            
            // Get memory information
            struct sysinfo si;
            if (sysinfo(&si) == 0) {
                systemInfo.TotalSystemMemoryGiB = (si.totalram * si.mem_unit) / (1024 * 1024 * 1024);
            }
            
            // Read DMI information for hardware details
            std::string dmiProductName = readFileContent("/sys/class/dmi/id/product_name");
            std::string dmiProductVersion = readFileContent("/sys/class/dmi/id/product_version");
            std::string dmiProductSerial = readFileContent("/sys/class/dmi/id/product_serial");
            std::string dmiBoardVendor = readFileContent("/sys/class/dmi/id/board_vendor");
            std::string dmiBoardName = readFileContent("/sys/class/dmi/id/board_name");
            std::string dmiBiosVendor = readFileContent("/sys/class/dmi/id/bios_vendor");
            std::string dmiBiosVersion = readFileContent("/sys/class/dmi/id/bios_version");
            std::string dmiBiosDate = readFileContent("/sys/class/dmi/id/bios_date");
            
            systemInfo.Manufacturer = trimString(dmiBoardVendor);
            systemInfo.Model = trimString(dmiProductName);
            systemInfo.SerialNumber = trimString(dmiProductSerial);
            systemInfo.BIOSVendor = trimString(dmiBiosVendor);
            systemInfo.BIOSVersion = trimString(dmiBiosVersion);
            systemInfo.BIOSReleaseDate = trimString(dmiBiosDate);
            
            // Get UUID
            std::string uuid = readFileContent("/sys/class/dmi/id/product_uuid");
            systemInfo.UUID = trimString(uuid);
            
            // Get processor information
            std::ifstream cpuinfo("/proc/cpuinfo");
            if (cpuinfo.is_open()) {
                std::string line;
                uint32_t processorCount = 0;
                std::string processorModel;
                
                while (std::getline(cpuinfo, line)) {
                    if (line.find("processor") == 0) {
                        processorCount++;
                    } else if (line.find("model name") != std::string::npos) {
                        size_t colonPos = line.find(':');
                        if (colonPos != std::string::npos) {
                            processorModel = trimString(line.substr(colonPos + 1));
                        }
                    }
                }
                cpuinfo.close();
                
                systemInfo.ProcessorCount = processorCount;
                systemInfo.ProcessorModel = processorModel;
                
                // Get core and thread count
                std::string cpuCores = readFileContent("/proc/cpuinfo");
                std::regex coresRegex(R"(cpu cores\s*:\s*(\d+))");
                std::regex siblingsRegex(R"(siblings\s*:\s*(\d+))");
                std::smatch match;
                
                if (std::regex_search(cpuCores, match, coresRegex)) {
                    systemInfo.ProcessorCores = std::stoul(match[1].str());
                }
                if (std::regex_search(cpuCores, match, siblingsRegex)) {
                    systemInfo.ProcessorThreads = std::stoul(match[1].str());
                }
            }
            
            // Set default status values
            systemInfo.PowerState = "On";
            systemInfo.Status = "OK";
            systemInfo.Health = "OK";
            systemInfo.State = "Enabled";
            systemInfo.BootSourceOverrideEnabled = "Disabled";
            systemInfo.BootSourceOverrideTarget = "None";
            systemInfo.ChassisType = "RackMount";
            systemInfo.AssetTag = "";
            systemInfo.PartNumber = "";
            systemInfo.SKU = "";
            systemInfo.MemoryModulesCount = 0;
            systemInfo.StorageControllersCount = 0;
            systemInfo.StorageDrivesCount = 0;
            systemInfo.NetworkAdaptersCount = 0;
            systemInfo.LastBootTime = "";
            systemInfo.LastResetTime = "";
            
            return true;
        } catch (const std::exception& e) {
            std::cerr << "Error collecting system information: " << e.what() << std::endl;
            return false;
        }
    }

    bool SystemInfoCollector::collectNetworkInterfaces() {
        try {
            networkInterfaces.clear();
            
            // Read network interfaces from /proc/net/dev
            std::ifstream netDev("/proc/net/dev");
            if (!netDev.is_open()) {
                return false;
            }
            
            std::string line;
            std::getline(netDev, line); // Skip header lines
            std::getline(netDev, line);
            
            while (std::getline(netDev, line)) {
                size_t colonPos = line.find(':');
                if (colonPos != std::string::npos) {
                    std::string interfaceName = trimString(line.substr(0, colonPos));
                    
                    // Skip loopback interface
                    if (interfaceName == "lo") {
                        continue;
                    }
                    
                    NetworkInterface netInterface;
                    netInterface.Id = std::to_string(networkInterfaces.size() + 1);
                    netInterface.Name = interfaceName;
                    netInterface.Description = "Network Interface " + interfaceName;
                    
                    // Get MAC address
                    std::string macPath = "/sys/class/net/" + interfaceName + "/address";
                    netInterface.MACAddress = trimString(readFileContent(macPath));
                    
                    // Get link status
                    std::string operstatePath = "/sys/class/net/" + interfaceName + "/operstate";
                    std::string operstate = trimString(readFileContent(operstatePath));
                    netInterface.LinkStatus = (operstate == "up") ? "Up" : "Down";
                    
                    // Get speed
                    std::string speedPath = "/sys/class/net/" + interfaceName + "/speed";
                    std::string speedStr = trimString(readFileContent(speedPath));
                    if (!speedStr.empty() && speedStr != "-1") {
                        netInterface.SpeedMbps = std::stoul(speedStr);
                    } else {
                        netInterface.SpeedMbps = 0;
                    }
                    
                    // Get IP addresses (simplified)
                    std::string ipCmd = "ip addr show " + interfaceName + " | grep 'inet ' | head -1 | awk '{print $2}' | cut -d'/' -f1";
                    netInterface.IPv4Address = trimString(executeCommand(ipCmd));
                    
                    networkInterfaces.push_back(netInterface);
                }
            }
            netDev.close();
            
            systemInfo.NetworkAdaptersCount = networkInterfaces.size();
            return true;
        } catch (const std::exception& e) {
            std::cerr << "Error collecting network interfaces: " << e.what() << std::endl;
            return false;
        }
    }

    bool SystemInfoCollector::collectMemoryModules() {
        try {
            memoryModules.clear();
            
            // Read memory information from /proc/meminfo
            std::ifstream meminfo("/proc/meminfo");
            if (!meminfo.is_open()) {
                return false;
            }
            
            std::string line;
            while (std::getline(meminfo, line)) {
                if (line.find("MemTotal") != std::string::npos) {
                    // Create a virtual memory module entry for total system memory
                    MemoryModule memModule;
                    memModule.Id = "1";
                    memModule.Name = "System Memory";
                    memModule.Description = "Total System Memory";
                    memModule.Manufacturer = "Unknown";
                    memModule.Model = "System RAM";
                    memModule.SerialNumber = "";
                    memModule.Status = "OK";
                    memModule.MemoryType = "DDR4"; // Default assumption
                    
                    // Parse memory size
                    std::regex memRegex(R"(MemTotal:\s*(\d+)\s*kB)");
                    std::smatch match;
                    if (std::regex_search(line, match, memRegex)) {
                        uint64_t totalKB = std::stoull(match[1].str());
                        memModule.CapacityMiB = totalKB / 1024;
                    }
                    
                    memModule.SpeedMHz = 0; // Not easily available from /proc/meminfo
                    memoryModules.push_back(memModule);
                    break;
                }
            }
            meminfo.close();
            
            systemInfo.MemoryModulesCount = memoryModules.size();
            return true;
        } catch (const std::exception& e) {
            std::cerr << "Error collecting memory modules: " << e.what() << std::endl;
            return false;
        }
    }

    bool SystemInfoCollector::collectStorageDrives() {
        try {
            storageDrives.clear();
            
            // Read block devices from /proc/partitions
            std::ifstream partitions("/proc/partitions");
            if (!partitions.is_open()) {
                return false;
            }
            
            std::string line;
            std::getline(partitions, line); // Skip header
            
            while (std::getline(partitions, line)) {
                std::istringstream iss(line);
                std::string major, minor, blocks, name;
                iss >> major >> minor >> blocks >> name;
                
                // Skip loop devices and only process main storage devices
                if (name.find("loop") == 0 || name.find("ram") == 0) {
                    continue;
                }
                
                // Check if it's a main device (not a partition)
                if (name.find_first_of("0123456789") == std::string::npos) {
                    StorageDrive drive;
                    drive.Id = std::to_string(storageDrives.size() + 1);
                    drive.Name = name;
                    drive.Description = "Storage Drive " + name;
                    drive.Manufacturer = "Unknown";
                    drive.Model = "Unknown";
                    drive.SerialNumber = "";
                    drive.Status = "OK";
                    drive.MediaType = "SSD"; // Default assumption
                    
                    // Get capacity
                    if (!blocks.empty()) {
                        drive.CapacityBytes = std::stoull(blocks) * 1024; // blocks are in 1KB units
                    }
                    
                    storageDrives.push_back(drive);
                }
            }
            partitions.close();
            
            systemInfo.StorageDrivesCount = storageDrives.size();
            return true;
        } catch (const std::exception& e) {
            std::cerr << "Error collecting storage drives: " << e.what() << std::endl;
            return false;
        }
    }

    void SystemInfoCollector::displaySystemInfo() const {
        std::cout << "\n=== REDFISH COMPUTER SYSTEM INFORMATION ===" << std::endl;
        std::cout << "ID: " << systemInfo.Id << std::endl;
        std::cout << "Name: " << systemInfo.Name << std::endl;
        std::cout << "Description: " << systemInfo.Description << std::endl;
        std::cout << "Manufacturer: " << systemInfo.Manufacturer << std::endl;
        std::cout << "Model: " << systemInfo.Model << std::endl;
        std::cout << "Serial Number: " << systemInfo.SerialNumber << std::endl;
        std::cout << "UUID: " << systemInfo.UUID << std::endl;
        std::cout << "Host Name: " << systemInfo.HostName << std::endl;
        std::cout << "Asset Tag: " << systemInfo.AssetTag << std::endl;
        std::cout << "Part Number: " << systemInfo.PartNumber << std::endl;
        std::cout << "SKU: " << systemInfo.SKU << std::endl;
        std::cout << "Chassis Type: " << systemInfo.ChassisType << std::endl;
        
        std::cout << "\n--- Status Information ---" << std::endl;
        std::cout << "Power State: " << systemInfo.PowerState << std::endl;
        std::cout << "Status: " << systemInfo.Status << std::endl;
        std::cout << "Health: " << systemInfo.Health << std::endl;
        std::cout << "State: " << systemInfo.State << std::endl;
        
        std::cout << "\n--- Boot Information ---" << std::endl;
        std::cout << "Boot Source Override Enabled: " << systemInfo.BootSourceOverrideEnabled << std::endl;
        std::cout << "Boot Source Override Target: " << systemInfo.BootSourceOverrideTarget << std::endl;
        
        std::cout << "\n--- Operating System Information ---" << std::endl;
        std::cout << "OS Type: " << systemInfo.OSType << std::endl;
        std::cout << "OS Name: " << systemInfo.OSName << std::endl;
        std::cout << "OS Version: " << systemInfo.OSVersion << std::endl;
        std::cout << "Kernel Version: " << systemInfo.KernelVersion << std::endl;
        
        std::cout << "\n--- BIOS Information ---" << std::endl;
        std::cout << "BIOS Vendor: " << systemInfo.BIOSVendor << std::endl;
        std::cout << "BIOS Version: " << systemInfo.BIOSVersion << std::endl;
        std::cout << "BIOS Release Date: " << systemInfo.BIOSReleaseDate << std::endl;
        
        std::cout << "\n--- Hardware Information ---" << std::endl;
        std::cout << "Total System Memory: " << systemInfo.TotalSystemMemoryGiB << " GiB" << std::endl;
        std::cout << "Memory Modules Count: " << systemInfo.MemoryModulesCount << std::endl;
        std::cout << "Processor Count: " << systemInfo.ProcessorCount << std::endl;
        std::cout << "Processor Model: " << systemInfo.ProcessorModel << std::endl;
        std::cout << "Processor Cores: " << systemInfo.ProcessorCores << std::endl;
        std::cout << "Processor Threads: " << systemInfo.ProcessorThreads << std::endl;
        std::cout << "Storage Controllers Count: " << systemInfo.StorageControllersCount << std::endl;
        std::cout << "Storage Drives Count: " << systemInfo.StorageDrivesCount << std::endl;
        std::cout << "Network Adapters Count: " << systemInfo.NetworkAdaptersCount << std::endl;
        
        if (!systemInfo.LastBootTime.empty()) {
            std::cout << "Last Boot Time: " << systemInfo.LastBootTime << std::endl;
        }
        if (!systemInfo.LastResetTime.empty()) {
            std::cout << "Last Reset Time: " << systemInfo.LastResetTime << std::endl;
        }
    }

    void SystemInfoCollector::displayNetworkInterfaces() const {
        std::cout << "\n=== NETWORK INTERFACES ===" << std::endl;
        if (networkInterfaces.empty()) {
            std::cout << "No network interfaces found." << std::endl;
            return;
        }
        
        for (const auto& interface : networkInterfaces) {
            std::cout << "\n--- Interface " << interface.Id << " ---" << std::endl;
            std::cout << "Name: " << interface.Name << std::endl;
            std::cout << "Description: " << interface.Description << std::endl;
            std::cout << "MAC Address: " << interface.MACAddress << std::endl;
            std::cout << "Link Status: " << interface.LinkStatus << std::endl;
            std::cout << "Speed: " << interface.SpeedMbps << " Mbps" << std::endl;
            std::cout << "IPv4 Address: " << interface.IPv4Address << std::endl;
            std::cout << "IPv6 Address: " << interface.IPv6Address << std::endl;
        }
    }

    void SystemInfoCollector::displayMemoryModules() const {
        std::cout << "\n=== MEMORY MODULES ===" << std::endl;
        if (memoryModules.empty()) {
            std::cout << "No memory modules found." << std::endl;
            return;
        }
        
        for (const auto& module : memoryModules) {
            std::cout << "\n--- Memory Module " << module.Id << " ---" << std::endl;
            std::cout << "Name: " << module.Name << std::endl;
            std::cout << "Description: " << module.Description << std::endl;
            std::cout << "Manufacturer: " << module.Manufacturer << std::endl;
            std::cout << "Model: " << module.Model << std::endl;
            std::cout << "Serial Number: " << module.SerialNumber << std::endl;
            std::cout << "Capacity: " << module.CapacityMiB << " MiB" << std::endl;
            std::cout << "Speed: " << module.SpeedMHz << " MHz" << std::endl;
            std::cout << "Memory Type: " << module.MemoryType << std::endl;
            std::cout << "Status: " << module.Status << std::endl;
        }
    }

    void SystemInfoCollector::displayStorageDrives() const {
        std::cout << "\n=== STORAGE DRIVES ===" << std::endl;
        if (storageDrives.empty()) {
            std::cout << "No storage drives found." << std::endl;
            return;
        }
        
        for (const auto& drive : storageDrives) {
            std::cout << "\n--- Storage Drive " << drive.Id << " ---" << std::endl;
            std::cout << "Name: " << drive.Name << std::endl;
            std::cout << "Description: " << drive.Description << std::endl;
            std::cout << "Manufacturer: " << drive.Manufacturer << std::endl;
            std::cout << "Model: " << drive.Model << std::endl;
            std::cout << "Serial Number: " << drive.SerialNumber << std::endl;
            std::cout << "Capacity: " << (drive.CapacityBytes / (1024 * 1024 * 1024)) << " GB" << std::endl;
            std::cout << "Media Type: " << drive.MediaType << std::endl;
            std::cout << "Status: " << drive.Status << std::endl;
        }
    }

    void SystemInfoCollector::displayAllInformation() const {
        displaySystemInfo();
        displayNetworkInterfaces();
        displayMemoryModules();
        displayStorageDrives();
    }

} // namespace RedfishSystemInfo