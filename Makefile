CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Iinclude #turn on warnings and include the
#											  `include` dir for header files
TARGET = rtsched.exe

SRCS = $(wildcard src/*.cpp src/*/*.cpp)
HDRS = $(wildcard include/*/*.hpp)


$(TARGET): $(SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET) $(ARGS)

generate: $(TARGET)
	./$(TARGET) generate --seed 42

clean:
	del /Q /F $(TARGET)

.PHONY: run clean generate