#include "esp_board_manager_includes.h"

#if __has_include("port/esp_io_expander_ch422g.h")
#include "port/esp_io_expander_ch422g.h"

__attribute__((weak)) esp_err_t io_expander_factory_entry_t(
    i2c_master_bus_handle_t bus, const uint16_t address,
    esp_io_expander_handle_t *handle)
{
    const i2c_device_config_t config =
        ESP_IO_EXPANDER_I2C_CH422G_DEVICE_CFG(address, 400000);
    return esp_io_expander_new_i2c_ch422g(bus, &config, handle);
}
#endif
