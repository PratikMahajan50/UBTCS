# Redfish System Information Collector

A C++ application designed for embedded Linux systems that retrieves and displays system information following Redfish standards. This application is specifically tailored for firmware engineers working on Redfish-compliant systems.

## Features

- **Redfish Standards Compliance**: Follows Redfish ComputerSystem resource schema
- **Comprehensive System Information**: Retrieves hardware, software, and configuration details
- **Embedded System Optimized**: Lightweight and efficient for resource-constrained environments
- **Modular Design**: Clean separation of concerns with extensible architecture
- **Cross-Platform**: Designed for Linux-based embedded systems

## System Information Collected

### Computer System Properties
- Basic identification (ID, Name, Description, Manufacturer, Model)
- Serial numbers, UUID, Asset tags
- Power state and system status
- Boot configuration
- Chassis information

### Hardware Information
- **Processors**: Count, model, cores, threads
- **Memory**: Total system memory, memory modules
- **Storage**: Storage controllers and drives
- **Network**: Network adapters and interfaces

### Software Information
- Operating system details
- Kernel version
- BIOS information

### Network Interfaces
- Interface names and descriptions
- MAC addresses
- Link status and speed
- IP addresses (IPv4/IPv6)

### Memory Modules
- Module specifications
- Capacity and speed
- Memory type and status

### Storage Drives
- Drive identification
- Capacity and media type
- Status information

## Building the Application

### Prerequisites
- C++11 compatible compiler (GCC 4.8+ or Clang 3.3+)
- Linux system with standard development tools
- Make build system

### Compilation

```bash
# Basic build
make

# Debug build with symbols
make debug

# Optimized release build
make release

# Static binary (for embedded systems)
make static

# Clean build artifacts
make clean
```

### Cross-Compilation

For embedded systems with different architectures, modify the Makefile:

```makefile
CROSS_COMPILE = arm-linux-gnueabihf-
CXX = $(CROSS_COMPILE)g++
CXXFLAGS += -march=armv7-a -mfpu=neon
```

## Usage

### Basic Usage
```bash
./redfish_system_info
```

### Installation
```bash
# Install to system
sudo make install

# Uninstall
sudo make uninstall
```

## Output Format

The application displays information in a structured format following Redfish standards:

```
=== REDFISH COMPUTER SYSTEM INFORMATION ===
ID: 1
Name: System
Description: Computer System
Manufacturer: [Manufacturer Name]
Model: [Model Name]
Serial Number: [Serial Number]
...

=== NETWORK INTERFACES ===
--- Interface 1 ---
Name: eth0
Description: Network Interface eth0
MAC Address: 00:11:22:33:44:55
Link Status: Up
Speed: 1000 Mbps
...
```

## Architecture

### Class Structure
- `SystemInfoCollector`: Main class for information collection
- `SystemInfo`: Structure containing ComputerSystem properties
- `NetworkInterface`: Network interface information
- `MemoryModule`: Memory module details
- `StorageDrive`: Storage drive information

### Key Methods
- `collectSystemInformation()`: Gathers basic system data
- `collectNetworkInterfaces()`: Enumerates network adapters
- `collectMemoryModules()`: Collects memory information
- `collectStorageDrives()`: Identifies storage devices
- `displayAllInformation()`: Outputs formatted information

## Embedded System Considerations

### Resource Usage
- Minimal memory footprint
- Efficient file system access
- No external dependencies beyond standard libraries

### Error Handling
- Graceful degradation when information is unavailable
- Comprehensive error reporting
- Safe handling of missing system files

### Security
- Read-only access to system information
- No privileged operations required
- Safe parsing of system files

## Redfish Compliance

This application implements the following Redfish schema elements:

- **ComputerSystem** resource properties
- **NetworkInterface** collection
- **Memory** collection
- **Storage** collection
- Standard status and health indicators

## Troubleshooting

### Common Issues

1. **Permission Denied**: Ensure the application has read access to `/proc` and `/sys` filesystems
2. **Missing Information**: Some hardware details may not be available on all systems
3. **Compilation Errors**: Verify C++11 support and required headers

### Debug Mode
Build with debug symbols for troubleshooting:
```bash
make debug
gdb ./redfish_system_info
```

## Contributing

This application is designed for embedded firmware development. When extending:

1. Follow Redfish schema standards
2. Maintain embedded system compatibility
3. Add appropriate error handling
4. Update documentation

## License

This project is designed for embedded system development and follows industry standards for Redfish compliance.

## Version History

- **v1.0.0**: Initial release with basic Redfish ComputerSystem support
- Comprehensive system information collection
- Network, memory, and storage enumeration
- Embedded system optimization