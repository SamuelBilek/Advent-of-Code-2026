CXX = g++
SRC = $(shell find src -name '*.cpp')
EXEC_NAME = program.exe

BUILD ?= debug

DIST_DIR = dist
ASSET_DIR = assets

ifeq ($(BUILD), debug)
	DBGFLAGS = -g -O0 -DDEBUG
else ifeq ($(BUILD), release)
	DBGFLAGS = -O2 -DNDEBUG
else
	$(error Uknown build configuration: $(BUILD))
endif

CXXFLAGS = -std=c++20 -Wall -Wfatal-errors \
            $(DBGFLAGS)\

build:
	mkdir -p $(DIST_DIR)

	$(CXX) $(CXXFLAGS) $(SRC) -o $(DIST_DIR)/$(EXEC_NAME)

	mkdir -p $(DIST_DIR)/$(ASSET_DIR)
	cp -r $(ASSET_DIR)/* $(DIST_DIR)/$(ASSET_DIR)/

run:
	./$(DIST_DIR)/$(EXEC_NAME)

clean:
	rm -rf $(DIST_DIR)