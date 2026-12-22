CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra

SPI_TARGET := spi_test
SPI_SOURCE := spi_test.cpp
SPI_HEADER := ../../sensor/incl/spi_device.hpp

BMP581_TARGET := bmp581_test
BMP581_SOURCE := bmp581_test.cpp
BMP581_HEADERS := ../../sensor/src/bmp581.hpp ../../sensor/incl/spi_device.hpp

.PHONY: all run run-bmp581 clean

all: $(SPI_TARGET) $(BMP581_TARGET)

$(SPI_TARGET): $(SPI_SOURCE) $(SPI_HEADER)
	$(CXX) $(CXXFLAGS) $(SPI_SOURCE) -o $@

$(BMP581_TARGET): $(BMP581_SOURCE) $(BMP581_HEADERS)
	$(CXX) $(CXXFLAGS) $(BMP581_SOURCE) -o $@

run: $(SPI_TARGET)
	./$(SPI_TARGET)

run-bmp581: $(BMP581_TARGET)
	./$(BMP581_TARGET)

clean:
	rm -f $(SPI_TARGET) $(BMP581_TARGET)
