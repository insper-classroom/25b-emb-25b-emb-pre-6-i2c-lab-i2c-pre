#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>

#include "pico/stdlib.h"
#include <stdio.h>
#include "hardware/gpio.h"
#include "hardware/i2c.h"

const int I2C_SDA_GPIO = 20;
const int I2C_SCL_GPIO = 21;
const int BMP280_ADDR  = 0x76;

void i2c_task(void *p) {
    i2c_init(i2c_default, 400 * 1000);
    gpio_set_function(I2C_SDA_GPIO, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL_GPIO, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA_GPIO);
    gpio_pull_up(I2C_SCL_GPIO);

    // TODO
    // read id chip BMP280
    uint8_t buffer[32];
    printf("BMP280 ID: 0x%X \n", buffer[0]);

    while (1) vTaskDelay(pdMS_TO_TICKS(200));
}

int main() {
    stdio_init_all();
    printf("Start RTOS \n");
    xTaskCreate(i2c_task, "i2c task", 4096, NULL, 1, NULL);
    vTaskStartScheduler();
    while (true) {}
}