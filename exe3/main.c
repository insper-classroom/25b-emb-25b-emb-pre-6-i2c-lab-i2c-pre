#include <FreeRTOS.h>
#include <task.h>
#include <semphr.h>
#include <queue.h>

#include "pico/stdlib.h"
#include <stdio.h>

#include "hardware/gpio.h"
#include "hardware/i2c.h"

const int I2C_SDA_GPIO = 20;
const int I2C_SCL_GPIO = 21;

static uint8_t bmp_read_id(uint8_t addr) {
    uint8_t reg = 0xD0;
    uint8_t id  = 0x00;
    i2c_write_blocking(i2c_default, addr, &reg, 1, true);
    i2c_read_blocking(i2c_default,  addr, &id,  1, false);
    return id;
}

void i2c_task(void *p) {
    i2c_init(i2c_default, 400 * 1000);
    gpio_set_function(I2C_SDA_GPIO, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL_GPIO, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA_GPIO);
    gpio_pull_up(I2C_SCL_GPIO);

    vTaskDelay(pdMS_TO_TICKS(100));

    uint8_t id = bmp_read_id(0x76);
    if (id != 0x58) {
        id = bmp_read_id(0x77);
    }

    printf("BMP280 ID: 0x%02X \n", id);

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