#include "../../sensor/incl/spi_device.hpp"
#include <iostream>
#include <iomanip>

int main(){
    try {
        SpiDevice spi("/dev/spidev0.0", 500000, SPI_MODE_0);

        std::vector<uint8_t> tx = {0xAA, 0x55, 0xFF, 0x00, 0x42};
        std::vector<uint8_t> rx = spi.transfer(tx);

        std::cout << "SPI Loopback Test Executed\nTransmitted: ";
        for (auto b : tx) std::cout << "0x" << std::hex <<  static_cast<int>(b) << " ";
        std::cout << "\nReceived:   ";
        for (auto b : rx) std::cout << "0x" << std::hex << static_cast<int>(b) << " ";
        std::cout << "\n";

        if (tx == rx) {
            std::cout << "SUCCESS: SPI Loopback Verified.\n";
        } else {
            std::cout << "FAILURE: Transmit and Receive buffers mismatch.\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}