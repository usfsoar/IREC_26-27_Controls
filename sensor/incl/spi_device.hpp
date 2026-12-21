#ifndef SPI_DEVICE_HPP
#define SPI_DEVICE_HPP

#include <cstdint>
#include <string>
#include <vector>
#include <stdexcept>
#include <cstring>
#include <cerrno>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>

class SpiDevice {
    public: 

    SpiDevice(const std::string& devpath, uint32_t speed_hz, uint8_t mode = SPI_MODE_0, uint8_t bits = 8)
        : speed_hz_(speed_hz), bits_per_word_(bits), fd_(-1) {
        

        fd_ = ::open(devpath.c_str(), O_RDWR);
        if (fd_ < 0){
            throw std::runtime_error("Failed to open SPI device (" + devpath + "): " + std::strerror(errno));
        }

        if (::ioctl(fd_, SPI_IOC_WR_MODE, &mode) < 0){
            close_fd();
            throw std::runtime_error("Failed to set SPI_IOC_WR_MODE: " + std::string(std::strerror(errno)));
        }

        if (::ioctl(fd_, SPI_IOC_WR_BITS_PER_WORD, &bits_per_word_) < 0){
            close_fd();
            throw std::runtime_error("Failed to set SPI_IOC_WR_BITS_PER_WORD: " + std::string(std::strerror(errno)));
        }

        if (::ioctl(fd_, SPI_IOC_WR_MAX_SPEED_HZ, &speed_hz_) < 0) {
            close_fd();
            throw std::runtime_error("Failed to set SPI_IOC_WR_MAX_SPEED_HZ: " + std::string(std::strerror(errno)));
        }
    }

    virtual ~SpiDevice() {
        close_fd();
    }

    SpiDevice(const SpiDevice&) = delete;
    SpiDevice& operator=(const SpiDevice&) = delete;

    SpiDevice(SpiDevice&& other) noexcept
        :   fd_(other.fd_), speed_hz_(other.speed_hz_), bits_per_word_(other.bits_per_word_){
            other.fd_ = -1;
    }

    SpiDevice& operator=(SpiDevice&& other) noexcept {
        if (this != &other) {
            close_fd();
            fd_ = other.fd_;
            speed_hz_ = other.speed_hz_;
            bits_per_word_ = other.bits_per_word_;
            other.fd_ = -1;
        }
        return *this;
    }

    std::vector<uint8_t> transfer(const std::vector<uint8_t>& tx) {
        std::vector<uint8_t> rx(tx.size(), 0);

        struct spi_ioc_transfer tr{};
        std::memset(&tr, 0, sizeof(tr));

        tr.tx_buf = reinterpret_cast<uintptr_t>(tx.data());
        tr.rx_buf = reinterpret_cast<uintptr_t>(rx.data());
        tr.len = static_cast<uint32_t>(tx.size());
        tr.speed_hz = speed_hz_;
        tr.bits_per_word = bits_per_word_;
        tr.delay_usecs = 0;
        tr.cs_change = 0;

        if (::ioctl(fd_, SPI_IOC_MESSAGE(1), &tr) < 0) {
            throw std::runtime_error("SPI_IOC_MESSAGE transfer failed: " + std::string(std::strerror(errno)));
        }

        return rx;
    }

    std::vector<uint8_t> transfer_gapped(const std::vector<uint8_t>& tx, uint16_t gap_us) {
        const size_t n = tx.size();
        if (n==0) return {};

        std::vector<uint8_t> rx(n,0);
        std::vector<struct spi_ioc_transfer> transfers(n);
        std::memset(transfers.data(), 0, sizeof(struct spi_ioc_transfer) * n);

        for (size_t i = 0; i < n; ++i){
            transfers[i].tx_buf = reinterpret_cast<uintptr_t>(&tx[i]);
            transfers[i].rx_buf = reinterpret_cast<uintptr_t>(&rx[i]);
            transfers[i].len = 1;
            transfers[i].speed_hz = speed_hz_;
            transfers[i].bits_per_word = bits_per_word_;
            transfers[i].delay_usecs = gap_us;
            transfers[i].cs_change = 0;
        }

        if (::ioctl(fd_, SPI_IOC_MESSAGE(static_cast<int>(n)), transfers.data()) < 0){
            throw std::runtime_error("SPI_IOC_MESSAGE gapped transfer failed: " + std::string(std::strerror(errno)));
        }

        return rx;
    }

    protected:
    int fd_;
    uint32_t speed_hz_;
    uint8_t bits_per_word_;

    private:
    void close_fd() {
        if (fd_ >= 0){
            ::close(fd_);
            fd_ = -1;
        }
    }

};


#endif