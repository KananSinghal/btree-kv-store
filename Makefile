# Compiler
CXX = g++

# Compiler flags
# -std=c++17: Use C++17 standard
# -g: Include debug symbols
# -Wall: Turn on all warnings
CXXFLAGS = -std=c++17 -g -Wall -I./src

# Source files
SRCS = src/main.cpp src/BTree.cpp

# Executable name
TARGET = main

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET) *.o

run: all
	./$(TARGET)

.PHONY: all clean run