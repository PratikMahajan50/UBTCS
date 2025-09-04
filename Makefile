# Redfish System Information Collector Makefile
# For Embedded Linux Systems

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2 -g
LDFLAGS = 

# Target executable
TARGET = redfish_system_info

# Source files
SOURCES = main.cpp redfish_system_info.cpp
OBJECTS = $(SOURCES:.cpp=.o)

# Header files
HEADERS = redfish_system_info.h

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)
	@echo "Build complete: $(TARGET)"

# Compile source files to object files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET)
	@echo "Clean complete"

# Install target (for embedded systems)
install: $(TARGET)
	@echo "Installing $(TARGET) to /usr/local/bin/"
	sudo cp $(TARGET) /usr/local/bin/
	sudo chmod +x /usr/local/bin/$(TARGET)
	@echo "Installation complete"

# Uninstall target
uninstall:
	sudo rm -f /usr/local/bin/$(TARGET)
	@echo "Uninstallation complete"

# Debug build
debug: CXXFLAGS += -DDEBUG -g3
debug: $(TARGET)

# Release build
release: CXXFLAGS += -DNDEBUG -O3
release: clean $(TARGET)

# Static build (for embedded systems without dynamic libraries)
static: CXXFLAGS += -static
static: LDFLAGS += -static
static: $(TARGET)

# Cross-compilation example (uncomment and modify as needed)
# CROSS_COMPILE = arm-linux-gnueabihf-
# CXX = $(CROSS_COMPILE)g++
# CXXFLAGS += -march=armv7-a -mfpu=neon

# Help target
help:
	@echo "Available targets:"
	@echo "  all      - Build the application (default)"
	@echo "  clean    - Remove build artifacts"
	@echo "  debug    - Build with debug symbols"
	@echo "  release  - Build optimized release version"
	@echo "  static   - Build static binary"
	@echo "  install  - Install to /usr/local/bin/"
	@echo "  uninstall- Remove from /usr/local/bin/"
	@echo "  help     - Show this help message"

# Dependencies
main.o: main.cpp redfish_system_info.h
redfish_system_info.o: redfish_system_info.cpp redfish_system_info.h

# Phony targets
.PHONY: all clean debug release static install uninstall help