#include <avr/io.h>
#include <stdint.h>
#include "i2c.h"

#define TWI_TIMEOUT 60000UL
static uint8_t twi_wait(void)
{
    uint32_t n = TWI_TIMEOUT; //checks if interrupt flag is set
    while (!(TWCR0 & (1 << TWINT))) {
        if (--n == 0) return 0;
    }
    return 1;
}
static uint8_t twi_status(void) { return TWSR0 & 0xF8; } //i2c statuss

void i2c_init(uint32_t cpu_freq, uint32_t scl_freq)
{
    TWSR0 = 0; // prescaler 1
    TWBR0 = (uint8_t)((cpu_freq / scl_freq - 16UL) / 2UL);//register for 100KHz
    TWCR0 = (1 << TWEN);
}

i2c_status_t i2c_start(uint8_t address, uint8_t read)
{
    TWCR0 = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);//generate start condition
    if (!twi_wait()) return I2C_ERROR_START;
    uint8_t s = twi_status();
    if (s != 0x08 && s != 0x10) return I2C_ERROR_START;
    TWDR0 = (uint8_t)((address << 1) | (read ? 1 : 0)); //device addr
    TWCR0 = (1 << TWINT) | (1 << TWEN);
    if (!twi_wait()) return I2C_ERROR_ADDR_NACK; //check whether imu responded
    s = twi_status();
    if (s == 0x38) return I2C_ERROR_ARBITRATION;
    if (s != (read ? 0x40 : 0x18)) return I2C_ERROR_ADDR_NACK; //expected status
    return I2C_OK;
}
void i2c_stop(void)
{
    TWCR0 = (1 << TWINT) | (1 << TWEN) | (1 << TWSTO); //stop condition
}
i2c_status_t i2c_write(uint8_t data)
{
    TWDR0 = data;
    TWCR0 = (1 << TWINT) | (1 << TWEN);
    if (!twi_wait()) return I2C_ERROR_DATA_NACK;
    uint8_t s = twi_status();
    if (s == 0x38) return I2C_ERROR_ARBITRATION;
    return (s == 0x28) ? I2C_OK : I2C_ERROR_DATA_NACK;
}
uint8_t i2c_read_ack(void) //ack to keep reading
{
    TWCR0 = (1 << TWINT) | (1 << TWEN) | (1 << TWEA); 
    if (!twi_wait()) return 0;
    return TWDR0;
}
uint8_t i2c_read_nack(void) //nack for final byte
{
    TWCR0 = (1 << TWINT) | (1 << TWEN);
    if (!twi_wait()) return 0;
    return TWDR0;
}
i2c_status_t i2c_write_register(uint8_t address, uint8_t reg, uint8_t data)
{
    i2c_status_t s = i2c_start(address, I2C_WRITE);
    if (s == I2C_OK) s = i2c_write(reg);
    if (s == I2C_OK) s = i2c_write(data);
    i2c_stop();
    return s;
}
i2c_status_t i2c_read_burst(uint8_t address, uint8_t reg, uint8_t *data, uint8_t length)
{//read all acceleration 
    if (!data || length == 0) return I2C_ERROR_DATA_NACK;
    i2c_status_t s = i2c_start(address, I2C_WRITE);
    if (s == I2C_OK) s = i2c_write(reg);
    if (s == I2C_OK) s = i2c_start(address, I2C_READ); // repeated START
    if (s == I2C_OK) {
        for (uint8_t i = 0; i < length; ++i)
            data[i] = (i + 1 < length) ? i2c_read_ack() : i2c_read_nack();
    }
    i2c_stop();
    return s;
}
i2c_status_t i2c_read_register(uint8_t address, uint8_t reg, uint8_t *data)
{
    return i2c_read_burst(address, reg, data, 1);
}
