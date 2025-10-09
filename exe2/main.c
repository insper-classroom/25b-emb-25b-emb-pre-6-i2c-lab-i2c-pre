#include <FreeRTOS.h>
#include <task.h>
#include <semphr.h>
#include <queue.h>

#include "pico/stdlib.h"
#include <stdio.h>

#include "hardware/gpio.h"
#include "hardware/i2c.h"
#include "mpu6050.h"

const int I2C_CHIP_ADDRESS = 0x68;
const int I2C_SDA_GPIO = 20;   
const int I2C_SCL_GPIO = 21;  

void i2c_task(void *p) {
    i2c_init(i2c_default, 400 * 1000);
    gpio_set_function(I2C_SDA_GPIO, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL_GPIO, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA_GPIO);
    gpio_pull_up(I2C_SCL_GPIO);

    vTaskDelay(pdMS_TO_TICKS(100));

    uint8_t buffer[1];
    uint8_t reg_address;

    uint8_t wake_buf[2] = { MPUREG_PWR_MGMT_1, 0x01 };
    i2c_write_blocking(i2c_default, I2C_CHIP_ADDRESS, wake_buf, 2, false);
    vTaskDelay(pdMS_TO_TICKS(5));

    reg_address = 0x75;
    i2c_write_blocking(i2c_default, I2C_CHIP_ADDRESS, &reg_address, 1, true);
    i2c_read_blocking(i2c_default,  I2C_CHIP_ADDRESS, buffer, 1, false);
    printf("WHOAMI: 0x%X \n", buffer[0]);

    reg_address = 0x38;
    i2c_write_blocking(i2c_default, I2C_CHIP_ADDRESS, &reg_address, 1, true);
    i2c_read_blocking(i2c_default,  I2C_CHIP_ADDRESS, buffer, 1, false);
    printf("INT_ENABLE: 0x%X \n", buffer[0]);

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

int main() {
    stdio_init_all();
    printf("Start RTOS \n");

    xTaskCreate(i2c_task, "i2c task", 4096, NULL, 1, NULL);
    vTaskStartScheduler();

    while (true) {}
}