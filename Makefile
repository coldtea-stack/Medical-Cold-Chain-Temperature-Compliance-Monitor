CC = gcc
CXX = g++
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Iinclude
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
GTEST_LIBS ?= -lgtest -lgtest_main -pthread

BUILD_DIR = build
APP = $(BUILD_DIR)/cold_chain_monitor
TEST_APP = $(BUILD_DIR)/test_core

C_SOURCES = src/common.c src/validation.c src/storage_unit.c \
            src/temperature.c src/file_handler.c src/report.c
APP_SOURCES = $(C_SOURCES) src/main.c
APP_OBJECTS = $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(APP_SOURCES))
CORE_OBJECTS = $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(C_SOURCES))

.PHONY: all run test clean

all: $(APP)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(APP): $(APP_OBJECTS)
	$(CC) $(APP_OBJECTS) -o $@

$(BUILD_DIR)/test_core.o: tests/test_core.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TEST_APP): $(CORE_OBJECTS) $(BUILD_DIR)/test_core.o
	$(CXX) $(CORE_OBJECTS) $(BUILD_DIR)/test_core.o $(GTEST_LIBS) -o $@

run: all
	./$(APP)

test: $(TEST_APP)
	./$(TEST_APP)

clean:
	rm -rf $(BUILD_DIR)
