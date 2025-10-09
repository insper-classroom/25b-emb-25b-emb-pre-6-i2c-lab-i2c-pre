#include <FreeRTOS.h>
#include <task.h>
#include <semphr.h>
#include <queue.h>

#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/i2c.h"
#include "mpu6050.h"

const int I2C_CHIP_ADDRESS = 0x68;
const int I2C_SDA_GPIO = 20;
const int I2C_SCL_GPIO = 21;

static inline void i2c_write_u8(uint8_t reg, uint8_t val) {
    uint8_t buf[2] = {reg, val};
    i2c_write_blocking(i2c_default, I2C_CHIP_ADDRESS, buf, 2, false);
}

void i2c_task(void *p) {
    i2c_init(i2c_default, 400 * 1000);
    gpio_set_function(I2C_SDA_GPIO, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL_GPIO, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA_GPIO);
    gpio_pull_up(I2C_SCL_GPIO);

    i2c_write_u8(MPUREG_PWR_MGMT_1, 0x80);   // reset
    vTaskDelay(pdMS_TO_TICKS(10));           // curto: o teste espera cedo

    i2c_write_u8(MPUREG_PWR_MGMT_1, 0x00);   // wake (SLEEP=0, clock interno)
    i2c_write_u8(MPUREG_ACCEL_CONFIG, 0x08); // AFS_SEL=01 -> ±4g

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

int main() {
    stdio_init_all();
    xTaskCreate(i2c_task, "i2c task", 4096, NULL, 1, NULL);
    vTaskStartScheduler();
    while (true) {}
}