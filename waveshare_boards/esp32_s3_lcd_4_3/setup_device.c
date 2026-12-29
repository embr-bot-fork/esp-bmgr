#include "esp_board_manager_includes.h"

#if CONFIG_ESP_BOARD_DEV_GPIO_EXPANDER_SUPPORT
#include "../ch422g.h"

__attribute__((weak)) esp_err_t io_expander_factory_entry_t(
    i2c_master_bus_handle_t bus, const uint16_t address,
    esp_io_expander_handle_t *handle)
{
    return ch422g_create(bus, address, handle);
}
#endif
