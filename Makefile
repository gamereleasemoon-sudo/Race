CXX ?= g++
CXXFLAGS ?= -std=c++26 -fmodules-ts -Wall -Wextra -Wpedantic

BUILD_DIR := build
TARGET := $(BUILD_DIR)/race
OBJECTS := $(BUILD_DIR)/track.o $(BUILD_DIR)/car.o $(BUILD_DIR)/game.o $(BUILD_DIR)/main.o

.PHONY: all run clean

all: $(TARGET)

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/track.o: src/track.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/car.o: src/car.cpp $(BUILD_DIR)/track.o | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/game.o: src/game.cpp $(BUILD_DIR)/car.o $(BUILD_DIR)/track.o | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/main.o: src/main.cpp $(BUILD_DIR)/game.o | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) gcm.cache
