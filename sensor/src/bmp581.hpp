#ifndef BMP581_HPP
#define BMP581_HPP

#include "../incl/spi_device.hpp"
#include <chrono>


#define BMP581_DEFAULT_SPEED 1000000
// Define register map
#define BMP581_CMD          0x7E
#define BMP581_OSR_EFF      0x38
#define BMP581_ODR_CONFIG   0x37
#define BMP581_OSR_CONFIG          0x36
#define BMP581_OOR_CONFIG          0x35
#define BMP581_OOR_RANGE           0x34
#define BMP581_OOR_THR_P_MSB       0x33
#define BMP581_OOR_THR_P_LSB       0x32
#define BMP581_DSP_IIR             0x31
#define BMP581_DSP_CONFIG          0x30
#define BMP581_NVM_DATA_MSB        0x2D
#define BMP581_NVM_DATA_MSB        0x2C
#define BMP581_NVM_ADDR            0x2B
#define BMP581_FIFO_DATA           0x29
#define BMP581_STATUS              0x28
#define BMP581_INT_STATUS          0x27
#define BMP581_RESERVED_REG4       0x26
#define BMP581_RESERVED_REG3       0x25
#define BMP581_RESERVED_REG2       0x24
#define BMP581_RESERVED_REG1       0x23
#define BMP581_PRESS_DATA_MSB      0x22
#define BMP581_PRESS_DATA_LSB      0x21
#define BMP581_PRESS_DATA_XLSB     0x20
#define BMP581_TEMP_DATA_MSB       0x1F
#define BMP581_TEMP_DATA_LSB       0x1E
#define BMP581_TEMP_DATA_XLSB      0x1D
#define BMP581_RESERVED_REG_0      0x1C
#define BMP581_FIFO_SEL            0x18
#define BMP581_FIFO_COUNT          0x17
#define BMP581_FIFO_CONFIG         0x16
#define BMP581_INT_SOURCE          0x15
#define BMP581_INT_CONFIG          0x14
#define BMP581_DRIVE_CONFIG        0x13
#define BMP581_CHIP_STATUS         0x11
#define BMP581_REV_ID              0x02
#define BMP581_CHIP_ID             0x01

typedef enum {
    BMP581_SPI_DISABLE = 0b00,
    BMP581_SPI_MODE_12 = 0b01,
    BMP581_SPI_MODE_03 = 0b10,
    BMP581_AUTO_CONFIG = 0b11
} bmp581_hif_mode;

typedef enum {
    BMP581_4_WIRE = 0b0,
    BMP581_3_WIRE = 0b1
} bmp581_spi3_en;

typedef enum {
    BMP581_INT_PULSED = 0b0,
    BMP581_INT_LATCHED = 0b1
} bmp581_int_mode;

typedef enum {
    BMP581_INT_LOW = 0b0,
    BMP581_INT_HIGH = 0b1
} bmp581_int_pol;

typedef enum {
    BMP581_INT_ENABLE = 0b1,
    BMP581_INT_DISABLE = 0b0
} bmp581_int_en;

typedef enum {
    BMP581_OSR_T_1 =    0b000,
    BMP581_OSR_T_2 =    0b001,
    BMP581_OSR_T_4 =    0b010,
    BMP581_OSR_T_8 =    0b011,
    BMP581_OSR_T_16 =   0b100,
    BMP581_OSR_T_32 =   0b101,
    BMP581_OSR_T_64 =   0b110,
    BMP581_OSR_T_128 =  0b111,
} bmp581_osr_t;

typedef enum {
    BMP581_OSR_P_1 =    0b000,
    BMP581_OSR_P_2 =    0b001,
    BMP581_OSR_P_4 =    0b010,
    BMP581_OSR_P_8 =    0b011,
    BMP581_OSR_P_16 =   0b100,
    BMP581_OSR_P_32 =   0b101,
    BMP581_OSR_P_64 =   0b110,
    BMP581_OSR_P_128 =  0b111,
} bmp581_osr_p;


// Output data rate in mHz
typedef enum {
    BMP581_ODR_240000 = 0x0,
    BMP581_ODR_218537 = 0x1,
    BMP581_ODR_199111 = 0x2,
    BMP581_ODR_179200 = 0x3,
    BMP581_ODR_160000 = 0x4,
    BMP581_ODR_149333 = 0x5,
    BMP581_ODR_140000 = 0x6,
    BMP581_ODR_129855 = 0x7,
    BMP581_ODR_120000 = 0x8,
    BMP581_ODR_110164 = 0x9,
    BMP581_ODR_100299 = 0xA,
    BMP581_ODR_89600 = 0xB,
    BMP581_ODR_80000 = 0xC,
    BMP581_ODR_70000 = 0xD,
    BMP581_ODR_60000 = 0xE,
    BMP581_ODR_50056 = 0xF,
    BMP581_ODR_45025 = 0x10,
    BMP581_ODR_40000 = 0x11,
    BMP581_ODR_35000 = 0x12,
    BMP581_ODR_30000 = 0x13,
    BMP581_ODR_25005 = 0x14,
    BMP581_ODR_20000 = 0x15,
    BMP581_ODR_15000 = 0x16,
    BMP581_ODR_10000 = 0x17,
    BMP581_ODR_5000 = 0x18,
    BMP581_ODR_4000 = 0x19,
    BMP581_ODR_3000 = 0x1A,
    BMP581_ODR_2000 = 0x1B,
    BMP581_ODR_1000 = 0x1C,
    BMP581_ODR_500 = 0x1D,
    BMP581_ODR_250 = 0x1E,
    BMP581_ODR_125 = 0x1F
} bmp581_odr;

class bmp_data_packet {
public:
    int64_t time_ns;
    float pressure;
    float temperature;
    float altitude;
};

class BMP581 {
public:
    BMP581(const std::string& devpath, uint32_t speed = BMP581_DEFAULT_SPEED)
    : spi_(devpath, speed, SPI_MODE_0) {}

    bool begin(){

        uint8_t id = readRegister(BMP581_CHIP_ID);
        if(id == 0x00){
            return false;
        }

        uint8_t status = readRegister(BMP581_STATUS);
        if(!((status >> 1) & 1) || ((status >> 2) & 1)){
            return false;
        }

        uint8_t int_status = readRegister(BMP581_INT_STATUS);
        if(!((int_status>>4) & 1)){
            return false;
        }



        
        

        /*
        Other setup here
        */


        // SET OSR AND ODR
        uint8_t osr_config = (BMP581_OSR_T_2) | (BMP581_OSR_P_2 << 3) | (0x1 << 6);
        writeRegister(BMP581_OSR_CONFIG, osr_config);

        uint8_t odr_config = (BMP581_ODR_60000 << 2) | 0b01;
        writeRegister(BMP581_ODR_CONFIG, odr_config);

        return true;
    }

    uint8_t readRegister(uint8_t reg){
        std::vector<uint8_t> tx = { static_cast<uint8_t>(reg | 0x80), 0x00};
        std::vector<uint8_t> rx = spi_.transfer(tx);
        return rx[1];
    }

    void writeRegister(uint8_t reg, uint8_t value){
        std::vector<uint8_t> tx = { static_cast<uint8_t>(reg | 0x7F), value};
        spi_.transfer(tx);
    }

    bmp_data_packet get_data(){
        std::vector<uint8_t> tx(7, 0);
        tx[0] = static_cast<uint8_t>(BMP581_TEMP_DATA_XLSB | 0x80);
        const std::vector<uint8_t> rx = spi_.transfer(tx);

        int32_t temperature_raw =
            static_cast<uint32_t>(rx[1]) |
            (static_cast<uint32_t>(rx[2]) << 8) |
            (static_cast<uint32_t>(rx[3]) << 16);
        if (temperature_raw & 0x800000) {
            temperature_raw -= 0x1000000;
        }
        const uint32_t pressure_raw =
            static_cast<uint32_t>(rx[4]) |
            (static_cast<uint32_t>(rx[5]) << 8) |
            (static_cast<uint32_t>(rx[6]) << 16);

        bmp_data_packet data{};
        data.time_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count();
        data.temperature = static_cast<float>(temperature_raw) / 65536.0f;
        data.pressure = static_cast<float>(pressure_raw) / 64.0f;
        return data;
    }


private:
    SpiDevice spi_;
};

#endif