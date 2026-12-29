#include "esp_board_manager_includes.h"

#if CONFIG_ESP_BOARD_DEV_GPIO_EXPANDER_SUPPORT
#include "../ch422g.h"

#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// Select GT911 address 0x5D before Board Manager probes the touch device.
// GPIO4 is INT and CH422G EXIO1 is active-low RESET.
static esp_err_t reset_gt911(esp_io_expander_handle_t expander)
{
    esp_err_t err = gpio_set_level(GPIO_NUM_4, 0);
    if (err == ESP_OK) {
        err = gpio_set_direction(GPIO_NUM_4, GPIO_MODE_OUTPUT);
    }
    if (err == ESP_OK) {
        vTaskDelay(pdMS_TO_TICKS(10) + 1);
        err = esp_io_expander_set_level(expander, 1U << 1, 0);
    }
    if (err == ESP_OK) {
        vTaskDelay(pdMS_TO_TICKS(100) + 1);
        err = esp_io_expander_set_level(expander, 1U << 1, 1);
    }
    if (err == ESP_OK) {
        vTaskDelay(pdMS_TO_TICKS(200) + 1);
    }
    esp_err_t release = gpio_reset_pin(GPIO_NUM_4);
    return err == ESP_OK ? release : err;
}

__attribute__((weak)) esp_err_t io_expander_factory_entry_t(
    i2c_master_bus_handle_t bus, const uint16_t address,
    esp_io_expander_handle_t *handle)
{
    esp_err_t err = ch422g_create(bus, address, handle);
    if (err != ESP_OK) {
        return err;
    }
    err = reset_gt911(*handle);
    if (err != ESP_OK) {
        esp_io_expander_del(*handle);
        *handle = NULL;
    }
    return err;
}
#endif

#if CONFIG_ESP_BOARD_DEV_LCD_TOUCH_SUPPORT
#include "esp_lcd_touch_gt911.h"

__attribute__((weak)) esp_err_t lcd_touch_factory_entry_t(
    esp_lcd_panel_io_handle_t io, const esp_lcd_touch_config_t *config,
    esp_lcd_touch_handle_t *handle)
{
    return esp_lcd_touch_new_i2c_gt911(io, config, handle);
}
#endif
