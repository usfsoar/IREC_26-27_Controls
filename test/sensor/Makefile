CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra

TARGET := spi_test
SOURCE := spi_test.cpp
HEADER := ../../sensor/incl/spi_device.hpp

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCE) $(HEADER)
	$(CXX) $(CXXFLAGS) $(SOURCE) -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
