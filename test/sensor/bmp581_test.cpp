#include "../../sensor/src/bmp581.hpp"

#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>

namespace {

constexpr int kDefaultSampleCount = 10;

int parse_sample_count(const char* value) {
    char* end = nullptr;
    errno = 0;
    const long count = std::strtol(value, &end, 10);
    if (errno != 0 || end == value || *end != '\0' || count < 1) {
        throw std::invalid_argument("sample count must be a positive integer");
    }
    return static_cast<int>(count);
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc > 3) {
        std::cerr << "Usage: " << argv[0]
                  << " [SPI_DEVICE] [SAMPLE_COUNT]\n";
        return 2;
    }

    const std::string devpath = argc > 1 ? argv[1] : "/dev/spidev0.0";
    int sample_count = kDefaultSampleCount;

    try {
        if (argc > 2) {
            sample_count = parse_sample_count(argv[2]);
        }

        BMP581 sensor(devpath);

        std::cout << "BMP581 sensor test\n"
                  << "Device: " << devpath << "\n";

        if (!sensor.begin()) {
            std::cerr << "FAILURE: BMP581 did not pass initialization checks.\n";
            return 1;
        }

        std::cout << "Initialization: SUCCESS\n";
        std::cout << std::fixed << std::setprecision(3);

        for (int i = 0; i < sample_count; ++i) {
            const bmp_data_packet data = sensor.get_data();
            std::cout << "Sample " << (i + 1) << ": "
                      << "temperature=" << data.temperature << " C, "
                      << "pressure=" << data.pressure << " Pa\n";

            if (!std::isfinite(data.temperature) || !std::isfinite(data.pressure)) {
                std::cerr << "FAILURE: Sensor returned a non-finite value.\n";
                return 1;
            }
        }

        std::cout << "SUCCESS: Read " << sample_count
                  << " BMP581 data sample(s).\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }
}