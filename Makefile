# VARIABLES - can be changed per project
PROJ_NAME = app
COMP_VER = c++20

BUILD_DIR = build
SRC_DIRS = src


# Compiler settings
CXX = g++
# Uses specific version of compiler, looks for changes in .h files
CXXFLAGS = -Wall -g -std=$(COMP_VER) -MMD -MP
# Add -I to include folders so you can #include "header.h"
INC_FLAGS = -Iinclude -Isrc


# --- Files ---
# List all .cpp files here
SOURCES = $(shell find $(SRC_DIRS) -name '*.cpp')
# Map them to object files in build directory
OBJECTS = $(patsubst %.cpp, $(BUILD_DIR)/%.o, $(SOURCES))
# The name of the output executable; defaulted to app, can be changed per program
TARGET = $(BUILD_DIR)/$(PROJ_NAME)


#--- Rules ---
all: $(TARGET)

# Linking: combine all object files into the executable
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@

# Compile Rule: each .cpp file into a .o file
$(BUILD_DIR)/%.o: %.cpp | $(BUILD_DIR)
	mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INC_FLAGS) -c $< -o $@

# Create the build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Clean up command, type make clean to run
clean:
	rm -rf $(BUILD_DIR)

-include $(OBJECTS:.o=.d)

.PHONY: all clean
