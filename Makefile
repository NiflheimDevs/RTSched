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

PYTHON = python
gantt:
	$(PYTHON) scripts/gantt.py --in data/schedule.csv --out data/gantt.png
	$(PYTHON) scripts/gantt.py --in data/schedule.csv --start 0 --end 120 --out data/gantt_zoom.png

.PHONY: run clean generate