#include <stdint.h>
#include <util/delay.h>
#include "i2c.h"
#include "imu.h"

#define WHO_AM_I       0x0F
#define CTRL1_XL       0x10
#define CTRL2_G        0x11
#define CTRL3_C        0x12
#define STATUS_REG     0x1E
#define OUT_TEMP_L     0x20
#define EXPECTED_ID    0x6C

static uint8_t imu_address = 0x6A;
static IMU_Data_t latest;
static int16_t make_s16(uint8_t lo, uint8_t hi)
{
    return (int16_t)((uint16_t)lo | ((uint16_t)hi << 8));
}
int IMU_init(uint8_t addr)
{
    uint8_t id;
    imu_address = addr; // 7-bit address: 0x6A or 0x6B
    if (i2c_read_register(addr, WHO_AM_I, &id) != I2C_OK) return 1;
    if (id != EXPECTED_ID) return 2;
    // BDU=1, IF_INC=1. Keep other CTRL3_C bits at defaults.
    if (i2c_write_register(addr, CTRL3_C, 0x44) != I2C_OK) return 3;
    // Accelerometer: 104 Hz, +/-2g
    if (i2c_write_register(addr, CTRL1_XL, 0x40) != I2C_OK) return 4;
    // Gyroscope: 104 Hz, +/-250 dps
    if (i2c_write_register(addr, CTRL2_G, 0x40) != I2C_OK) return 5;
    _delay_ms(20);
    return 0;
}
int IMU_getAll(IMU_Data_t *imu)
{
    uint8_t b[14];
    if (!imu) return 1;
    if (i2c_read_burst(imu_address, OUT_TEMP_L, b, 14) != I2C_OK) return 2;
    imu->temperature = make_s16(b[0], b[1]);
    imu->gyro_x = make_s16(b[2], b[3]);
    imu->gyro_y = make_s16(b[4], b[5]);
    imu->gyro_z = make_s16(b[6], b[7]);
    imu->acc_x = make_s16(b[8], b[9]);
    imu->acc_y = make_s16(b[10], b[11]);
    imu->acc_z = make_s16(b[12], b[13]);
    latest = *imu;
    return 0;
}
int16_t IMU_getAccX(void) { IMU_Data_t d; return IMU_getAll(&d) == 0 ? d.acc_x : latest.acc_x; }
int16_t IMU_getAccY(void) { IMU_Data_t d; return IMU_getAll(&d) == 0 ? d.acc_y : latest.acc_y; }
int16_t IMU_getAccZ(void) { IMU_Data_t d; return IMU_getAll(&d) == 0 ? d.acc_z : latest.acc_z; }
int16_t IMU_getGyroX(void) { IMU_Data_t d; return IMU_getAll(&d) == 0 ? d.gyro_x : latest.gyro_x; }
int16_t IMU_getGyroY(void) { IMU_Data_t d; return IMU_getAll(&d) == 0 ? d.gyro_y : latest.gyro_y; }
int16_t IMU_getGyroZ(void) { IMU_Data_t d; return IMU_getAll(&d) == 0 ? d.gyro_z : latest.gyro_z; }
int16_t IMU_getTemp(void) { IMU_Data_t d; return IMU_getAll(&d) == 0 ? d.temperature : latest.temperature; }
int IMU_checkNewData(void)
{
    uint8_t status;
    if (i2c_read_register(imu_address, STATUS_REG, &status) != I2C_OK) return 0;
    return (status & 0x03) != 0;
}
