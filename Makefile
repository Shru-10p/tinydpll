CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude
SRC_DIR = src
BUILD_DIR = build
INCLUDE_DIR = include
TARGET = $(BUILD_DIR)/tinydpll
GENERATOR = $(BUILD_DIR)/generate
TEST_RUNNER = $(BUILD_DIR)/test
CORE_OBJS = $(BUILD_DIR)/dpll.o $(BUILD_DIR)/dimacs.o

all: $(TARGET) $(GENERATOR)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(TARGET): $(BUILD_DIR)/main.o $(CORE_OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $^

$(BUILD_DIR)/main.o: $(SRC_DIR)/main.cpp $(INCLUDE_DIR)/dpll.h $(INCLUDE_DIR)/dimacs.h $(INCLUDE_DIR)/types.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/main.cpp -o $(BUILD_DIR)/main.o

$(GENERATOR): $(SRC_DIR)/generate.cpp $(INCLUDE_DIR)/random_formula.h $(INCLUDE_DIR)/types.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(SRC_DIR)/generate.cpp -o $(GENERATOR)

$(BUILD_DIR)/dpll.o: $(SRC_DIR)/dpll.cpp $(INCLUDE_DIR)/dpll.h $(INCLUDE_DIR)/types.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/dpll.cpp -o $(BUILD_DIR)/dpll.o

$(BUILD_DIR)/dimacs.o: $(SRC_DIR)/dimacs.cpp $(INCLUDE_DIR)/dimacs.h $(INCLUDE_DIR)/types.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/dimacs.cpp -o $(BUILD_DIR)/dimacs.o

$(TEST_RUNNER): tests/test.cpp $(INCLUDE_DIR)/random_formula.h $(INCLUDE_DIR)/dpll.h $(INCLUDE_DIR)/types.h $(BUILD_DIR)/dpll.o | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) tests/test.cpp $(BUILD_DIR)/dpll.o -o $(TEST_RUNNER)

test: $(TEST_RUNNER)
	./$(TEST_RUNNER)

clean:
	rm -rf $(BUILD_DIR)

# Build with debug symbols
debug: CXXFLAGS = -std=c++17 -Wall -Wextra -g -Iinclude
debug: all

.PHONY: all clean debug test
