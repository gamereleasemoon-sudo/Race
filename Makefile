CXX ?= g++
CXXFLAGS ?= -std=c++26 -fmodules-ts -Wall -Wextra -Wpedantic
EMXX ?= em++
WASM_CXXFLAGS ?= -std=c++26 -fcxx-modules -Wall -Wextra -Wpedantic

BUILD_DIR := build
TARGET := $(BUILD_DIR)/race
OBJECTS := $(BUILD_DIR)/track.o $(BUILD_DIR)/car.o $(BUILD_DIR)/game.o $(BUILD_DIR)/main.o
WASM_BUILD_DIR := $(BUILD_DIR)/wasm
WASM_TARGET := $(WASM_BUILD_DIR)/race.html
WASM_OBJECTS := $(WASM_BUILD_DIR)/track.o $(WASM_BUILD_DIR)/car.o $(WASM_BUILD_DIR)/game.o $(WASM_BUILD_DIR)/main.o

.PHONY: all run wasm clean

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

wasm: $(WASM_TARGET)

$(WASM_BUILD_DIR):
	mkdir -p $@

$(WASM_BUILD_DIR)/track.o: src/track.cpp | $(WASM_BUILD_DIR)
	$(EMXX) $(WASM_CXXFLAGS) -x c++-module -fmodule-output=$(WASM_BUILD_DIR)/track.pcm -c $< -o $@

$(WASM_BUILD_DIR)/car.o: src/car.cpp $(WASM_BUILD_DIR)/track.o | $(WASM_BUILD_DIR)
	$(EMXX) $(WASM_CXXFLAGS) -x c++-module -fmodule-output=$(WASM_BUILD_DIR)/car.pcm -fmodule-file=race.track=$(WASM_BUILD_DIR)/track.pcm -c $< -o $@

$(WASM_BUILD_DIR)/game.o: src/game.cpp $(WASM_BUILD_DIR)/car.o $(WASM_BUILD_DIR)/track.o | $(WASM_BUILD_DIR)
	$(EMXX) $(WASM_CXXFLAGS) -x c++-module -fmodule-output=$(WASM_BUILD_DIR)/game.pcm -fmodule-file=race.car=$(WASM_BUILD_DIR)/car.pcm -fmodule-file=race.track=$(WASM_BUILD_DIR)/track.pcm -c $< -o $@

$(WASM_BUILD_DIR)/main.o: src/main.cpp $(WASM_BUILD_DIR)/game.o | $(WASM_BUILD_DIR)
	$(EMXX) $(WASM_CXXFLAGS) -fmodule-file=race.game=$(WASM_BUILD_DIR)/game.pcm -fmodule-file=race.car=$(WASM_BUILD_DIR)/car.pcm -fmodule-file=race.track=$(WASM_BUILD_DIR)/track.pcm -c $< -o $@

$(WASM_TARGET): $(WASM_OBJECTS)
	$(EMXX) $(WASM_OBJECTS) -o $@

clean:
	rm -rf $(BUILD_DIR) gcm.cache
