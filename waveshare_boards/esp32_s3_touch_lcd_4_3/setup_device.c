#include "esp_board_manager_includes.h"

#if CONFIG_ESP_BOARD_DEV_GPIO_EXPANDER_SUPPORT
#include <stdlib.h>
#include "driver/i2c_master.h"
#include "esp_io_expander.h"

// Stay aligned with ESP Board Manager's esp_io_expander API. Only implement
// the CH422G output bank used by this board.
typedef struct {
    esp_io_expander_t base;
    i2c_master_dev_handle_t control;
    i2c_master_dev_handle_t outputs;
    uint8_t levels;
} ch422g_t;

static esp_err_t write_levels(esp_io_expander_handle_t handle, uint32_t value)
{
    ch422g_t *chip = (ch422g_t *)handle;
    const uint8_t levels = (uint8_t)value;
    esp_err_t err = i2c_master_transmit(chip->outputs, &levels, 1, 1000);
    if (err == ESP_OK) {
        chip->levels = levels;
    }
    return err;
}

static esp_err_t read_levels(esp_io_expander_handle_t handle, uint32_t *value)
{
    // WR_IO is write-only. Report the last successful write.
    *value = ((ch422g_t *)handle)->levels;
    return ESP_OK;
}

static esp_err_t read_direction(esp_io_expander_handle_t handle, uint32_t *value)
{
    (void)handle;
    // IO0..7 share one output enable, so individual inputs are unsupported.
    *value = 0xff;
    return ESP_OK;
}

static esp_err_t write_direction(esp_io_expander_handle_t handle, uint32_t value)
{
    (void)handle;
    return value == 0xff ? ESP_OK : ESP_ERR_NOT_SUPPORTED;
}

static esp_err_t ch422g_reset(esp_io_expander_handle_t handle)
{
    ch422g_t *chip = (ch422g_t *)handle;
    const uint8_t enable_outputs = 0x01;
    esp_err_t err = i2c_master_transmit(chip->control, &enable_outputs, 1, 1000);
    return err == ESP_OK ? write_levels(handle, 0xff) : err;
}

static esp_err_t ch422g_del(esp_io_expander_handle_t handle)
{
    ch422g_t *chip = (ch422g_t *)handle;
    esp_err_t err = ESP_OK;
    if (chip->outputs) {
        err = i2c_master_bus_rm_device(chip->outputs);
    }
    if (chip->control) {
        esp_err_t ret = i2c_master_bus_rm_device(chip->control);
        if (err == ESP_OK) {
            err = ret;
        }
    }
    free(chip);
    return err;
}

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
    if (!bus || !handle || address != 0x24) {
        return ESP_ERR_INVALID_ARG;
    }
    *handle = NULL;
    ch422g_t *chip = calloc(1, sizeof(*chip));
    if (!chip) {
        return ESP_ERR_NO_MEM;
    }
    chip->base.config.io_count = 8;
    chip->base.read_input_reg = read_levels;
    chip->base.read_output_reg = read_levels;
    chip->base.write_output_reg = write_levels;
    chip->base.read_direction_reg = read_direction;
    chip->base.write_direction_reg = write_direction;
    chip->base.reset = ch422g_reset;
    chip->base.del = ch422g_del;

    // The CH422G encodes the register in the 7-bit I2C address.
    i2c_device_config_t config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = address, // WR_SET
        .scl_speed_hz = 400000,
    };
    esp_err_t err = i2c_master_bus_add_device(bus, &config, &chip->control);
    if (err == ESP_OK) {
        config.device_address = 0x38; // WR_IO
        err = i2c_master_bus_add_device(bus, &config, &chip->outputs);
    }
    if (err == ESP_OK) {
        err = ch422g_reset(&chip->base);
    }
    if (err == ESP_OK) {
        err = reset_gt911(&chip->base);
    }
    if (err != ESP_OK) {
        ch422g_del(&chip->base);
        return err;
    }
    *handle = &chip->base;
    return ESP_OK;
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
