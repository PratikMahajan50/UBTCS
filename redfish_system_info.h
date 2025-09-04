#ifndef REDFISH_SYSTEM_INFO_H
#define REDFISH_SYSTEM_INFO_H

#include <string>
#include <vector>
#include <map>
#include <cstdint>

namespace RedfishSystemInfo {

    // Redfish ComputerSystem resource properties
    struct SystemInfo {
        // Basic system identification
        std::string Id;
        std::string Name;
        std::string Description;
        std::string Manufacturer;
        std::string Model;
        std::string SerialNumber;
        std::string PartNumber;
        std::string SKU;
        std::string UUID;
        
        // Power state
        std::string PowerState;
        
        // Boot information
        std::string BootSourceOverrideEnabled;
        std::string BootSourceOverrideTarget;
        
        // System status
        std::string Status;
        std::string Health;
        std::string State;
        
        // Memory information
        uint64_t TotalSystemMemoryGiB;
        uint32_t MemoryModulesCount;
        
        // Processor information
        uint32_t ProcessorCount;
        std::string ProcessorModel;
        uint32_t ProcessorCores;
        uint32_t ProcessorThreads;
        
        // Storage information
        uint32_t StorageControllersCount;
        uint32_t StorageDrivesCount;
        
        // Network information
        uint32_t NetworkAdaptersCount;
        
        // BIOS information
        std::string BIOSVersion;
        std::string BIOSVendor;
        std::string BIOSReleaseDate;
        
        // Operating system information
        std::string OSType;
        std::string OSName;
        std::string OSVersion;
        std::string KernelVersion;
        
        // Hardware information
        std::string ChassisType;
        std::string AssetTag;
        std::string HostName;
        
        // Timestamps
        std::string LastBootTime;
        std::string LastResetTime;
    };

    // Network interface information
    struct NetworkInterface {
        std::string Id;
        std::string Name;
        std::string Description;
        std::string MACAddress;
        std::string LinkStatus;
        uint32_t SpeedMbps;
        std::string IPv4Address;
        std::string IPv6Address;
    };

    // Memory module information
    struct MemoryModule {
        std::string Id;
        std::string Name;
        std::string Description;
        std::string Manufacturer;
        std::string Model;
        std::string SerialNumber;
        uint32_t CapacityMiB;
        uint32_t SpeedMHz;
        std::string MemoryType;
        std::string Status;
    };

    // Storage drive information
    struct StorageDrive {
        std::string Id;
        std::string Name;
        std::string Description;
        std::string Manufacturer;
        std::string Model;
        std::string SerialNumber;
        uint64_t CapacityBytes;
        std::string MediaType;
        std::string Status;
    };

    // Main system information collector class
    class SystemInfoCollector {
    private:
        SystemInfo systemInfo;
        std::vector<NetworkInterface> networkInterfaces;
        std::vector<MemoryModule> memoryModules;
        std::vector<StorageDrive> storageDrives;
        
        // Helper methods
        std::string readFileContent(const std::string& filePath);
        std::string executeCommand(const std::string& command);
        std::string trimString(const std::string& str);
        std::vector<std::string> splitString(const std::string& str, char delimiter);
        uint64_t parseMemorySize(const std::string& sizeStr);
        
    public:
        SystemInfoCollector();
        ~SystemInfoCollector();
        
        // Main collection methods
        bool collectSystemInformation();
        bool collectNetworkInterfaces();
        bool collectMemoryModules();
        bool collectStorageDrives();
        
        // Display methods
        void displaySystemInfo() const;
        void displayNetworkInterfaces() const;
        void displayMemoryModules() const;
        void displayStorageDrives() const;
        void displayAllInformation() const;
        
        // Getters
        const SystemInfo& getSystemInfo() const { return systemInfo; }
        const std::vector<NetworkInterface>& getNetworkInterfaces() const { return networkInterfaces; }
        const std::vector<MemoryModule>& getMemoryModules() const { return memoryModules; }
        const std::vector<StorageDrive>& getStorageDrives() const { return storageDrives; }
    };

} // namespace RedfishSystemInfo

#endif // REDFISH_SYSTEM_INFO_H