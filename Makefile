# Options Backtesting Engine Makefile
# A robust build system for the options backtesting engine

# =============================================================================
# Configuration
# =============================================================================

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -g
INCLUDES = -Iinclude -Istrategies

# Directories
SRC_DIR = src
STRATEGIES_DIR = strategies
INCLUDE_DIR = include
BUILD_DIR = build
OUTPUT_DIR = output

# Target executable
TARGET = options_backtester

# =============================================================================
# File Discovery
# =============================================================================

# Find all source files
SRC_FILES = $(wildcard $(SRC_DIR)/*.cpp)
STRATEGY_FILES = $(wildcard $(STRATEGIES_DIR)/*.cpp)
MAIN_FILE = main.cpp

# Generate object file names
SRC_OBJS = $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRC_FILES))
STRATEGY_OBJS = $(patsubst $(STRATEGIES_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(STRATEGY_FILES))
MAIN_OBJ = $(BUILD_DIR)/main.o

# All object files
ALL_OBJS = $(MAIN_OBJ) $(SRC_OBJS) $(STRATEGY_OBJS)

# =============================================================================
# Build Rules
# =============================================================================

# Default target
all: $(TARGET)

# Create necessary directories
$(BUILD_DIR):
	@echo "Creating build directory..."
	@mkdir -p $(BUILD_DIR)

$(OUTPUT_DIR):
	@echo "Creating output directory..."
	@mkdir -p $(OUTPUT_DIR)

# Compile main.cpp
$(MAIN_OBJ): $(MAIN_FILE) | $(BUILD_DIR)
	@echo "Compiling main.cpp..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Compile source files from src/ directory
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Compile strategy files from strategies/ directory
$(BUILD_DIR)/%.o: $(STRATEGIES_DIR)/%.cpp | $(BUILD_DIR)
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Link the final executable
$(TARGET): $(ALL_OBJS) | $(OUTPUT_DIR)
	@echo "Linking $(TARGET)..."
	$(CXX) $(CXXFLAGS) -o $@ $(ALL_OBJS)
	@echo "Build completed successfully!"

# =============================================================================
# Utility Targets
# =============================================================================

# Build and run
run: $(TARGET)
	@echo "Running $(TARGET)..."
	./$(TARGET)

# Clean build artifacts
clean:
	@echo "Cleaning build files..."
	@rm -rf $(BUILD_DIR)
	@rm -f $(TARGET)
	@echo "Clean completed."

# Clean everything including output
clean-all: clean
	@echo "Cleaning output files..."
	@rm -rf $(OUTPUT_DIR)
	@echo "Full clean completed."

# Show build information
info:
	@echo "Build Configuration:"
	@echo "  Compiler: $(CXX)"
	@echo "  C++ Standard: C++17"
	@echo "  Source files: $(words $(SRC_FILES))"
	@echo "  Strategy files: $(words $(STRATEGY_FILES))"
	@echo "  Total object files: $(words $(ALL_OBJS))"
	@echo ""
	@echo "Source files:"
	@for file in $(SRC_FILES); do echo "  $$file"; done
	@echo ""
	@echo "Strategy files:"
	@for file in $(STRATEGY_FILES); do echo "  $$file"; done

# Show help
help:
	@echo "Options Backtesting Engine - Available Targets:"
	@echo ""
	@echo "  all       - Build the options backtester (default)"
	@echo "  run       - Build and run the backtester"
	@echo "  clean     - Remove build files"
	@echo "  clean-all - Remove build files and output"
	@echo "  info      - Show build configuration"
	@echo "  help      - Show this help message"
	@echo ""
	@echo "Examples:"
	@echo "  make        # Build the project"
	@echo "  make run    # Build and run"
	@echo "  make clean  # Clean build files"

# =============================================================================
# Dependencies (optional - for more precise builds)
# =============================================================================

# Include dependency files if they exist
-include $(ALL_OBJS:.o=.d)

# Generate dependency files
$(BUILD_DIR)/%.d: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	@echo "Generating dependencies for $<..."
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -MM -MT $(@:.d=.o) $< > $@

$(BUILD_DIR)/%.d: $(STRATEGIES_DIR)/%.cpp | $(BUILD_DIR)
	@echo "Generating dependencies for $<..."
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -MM -MT $(@:.d=.o) $< > $@

# =============================================================================
# Phony Targets
# =============================================================================

.PHONY: all run clean clean-all info help