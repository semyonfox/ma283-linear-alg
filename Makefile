# Makefile for Ireland Rail Spectral Analysis
# MA283 Linear Algebra Project

CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Wpedantic
DEBUG_FLAGS = -std=c++17 -g -O0 -Wall -Wextra -Wpedantic

# Directories
SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build
TEST_DIR = tests
RESULTS_DIR = results

# Target
TARGET = $(BUILD_DIR)/rail_analysis
TEST_TARGET = $(BUILD_DIR)/test_matrix
TEST_RAIL_TARGET = $(BUILD_DIR)/test_rail_network

# Source files
SOURCES = $(SRC_DIR)/Matrix.cpp $(SRC_DIR)/RailNetwork.cpp $(SRC_DIR)/Analysis.cpp $(SRC_DIR)/Outputs.cpp $(SRC_DIR)/main.cpp
OBJECTS = $(SOURCES:%.cpp=$(BUILD_DIR)/%.o)

TEST_SOURCES = $(TEST_DIR)/test_matrix.cpp $(SRC_DIR)/Matrix.cpp
TEST_OBJECTS = $(TEST_SOURCES:%.cpp=$(BUILD_DIR)/%.o)

TEST_RAIL_SOURCES = $(TEST_DIR)/test_rail_network.cpp $(SRC_DIR)/Matrix.cpp $(SRC_DIR)/RailNetwork.cpp $(SRC_DIR)/Analysis.cpp
TEST_RAIL_OBJECTS = $(TEST_RAIL_SOURCES:%.cpp=$(BUILD_DIR)/%.o)

# Default target
all: setup $(TARGET)

# Setup directories
setup:
	@mkdir -p $(BUILD_DIR)/$(SRC_DIR)
	@mkdir -p $(BUILD_DIR)/$(TEST_DIR)
	@mkdir -p $(RESULTS_DIR)
	@echo "Setup complete"

# Main executable
$(TARGET): $(OBJECTS)
	@echo "Linking $@..."
	@$(CXX) $(CXXFLAGS) $^ -o $@
	@echo "Build complete: $@"

# Object files
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	@echo "Compiling $<..."
	@$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Test executable
test: setup $(TEST_TARGET) $(TEST_RAIL_TARGET)
	@echo "Test builds complete: $(TEST_TARGET), $(TEST_RAIL_TARGET)"

$(TEST_TARGET): $(TEST_OBJECTS)
	@echo "Linking test executable..."
	@$(CXX) $(CXXFLAGS) $^ -o $@

$(TEST_RAIL_TARGET): $(TEST_RAIL_OBJECTS)
	@echo "Linking rail test executable..."
	@$(CXX) $(CXXFLAGS) $^ -o $@

# Run the main program
run: $(TARGET)
	@echo "Running analysis..."
	@$(TARGET)

# Run tests
run_tests: $(TEST_TARGET)
	@echo "Running unit tests..."
	@$(TEST_TARGET)

plot:
	@python3 scripts/plot_results.py

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	@rm -rf $(BUILD_DIR)
	@rm -f $(TARGET) $(TEST_TARGET) $(TEST_RAIL_TARGET)
	@echo "Clean complete"

# Clean everything including results
clean_all: clean
	@echo "Removing results..."
	@rm -rf $(RESULTS_DIR)/*
	@echo "Full clean complete"

# Debug build
debug: CXXFLAGS = $(DEBUG_FLAGS)
debug: clean $(TARGET)
	@echo "Debug build complete"

# Verbose build (shows all commands)
verbose: clean
	@echo "=== Verbose Build ==="
	@for src in $(SOURCES); do \
		echo "Compiling $$src"; \
		$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) -c $$src -o $(BUILD_DIR)/$$(basename $$src .cpp).o; \
	done
	@echo "Linking..."
	@$(CXX) $(CXXFLAGS) $(BUILD_DIR)/*.o -o $(TARGET)
	@echo "Build complete"

# Static analysis
check:
	@echo "Running static analysis..."
	@cppcheck --enable=all --suppress=missingIncludeSystem $(SRC_DIR) $(INCLUDE_DIR)

# Help
help:
	@echo "Ireland Rail Spectral Analysis - Build System"
	@echo ""
	@echo "Usage: make [target]"
	@echo ""
	@echo "Targets:"
	@echo "  all              - Build main executable (default)"
	@echo "  clean            - Remove build artifacts"
	@echo "  clean_all        - Remove all generated files"
	@echo "  test             - Build unit tests"
	@echo "  run              - Build and run main program"
	@echo "  run_tests        - Build and run tests"
	@echo "  plot             - Generate plots from latest results"
	@echo "  debug            - Build with debugging symbols"
	@echo "  check            - Run static analysis"
	@echo "  help             - Show this help message"
	@echo ""
	@echo "Examples:"
	@echo "  make clean && make     - Clean rebuild"
	@echo "  make test && make run_tests - Test the Matrix class"
	@echo "  make run              - Run full analysis"

.PHONY: all setup clean clean_all test run run_tests plot debug verbose check help
