#include <cstdio>
#include <string>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_log.h"
#include "esp_system.h"

namespace {
constexpr const char* TAG = "ESP32_CPP";

class BlinkOrHeartbeat {
public:
    explicit BlinkOrHeartbeat(std::string name) : name_(std::move(name)) {}

    void tick() {
        ++counter_;
        ESP_LOGI(TAG, "[%s] Tick #%lu | Heap libre: %lu bytes",
                 name_.c_str(),
                 static_cast<unsigned long>(counter_),
                 static_cast<unsigned long>(esp_get_free_heap_size()));
    }

private:
    std::string name_;
    uint32_t counter_{0};
};
} // namespace

// ESP-IDF requiere linkage en C para el punto de entrada app_main
extern "C" void app_main(void) {
    esp_chip_info_t chip_info{};
    esp_chip_info(&chip_info);

    uint32_t flash_size = 0;
    esp_flash_get_size(nullptr, &flash_size);

    ESP_LOGI(TAG, "¡Hola desde C++ (%ld) en ESP-IDF %s!", __cplusplus, esp_get_idf_version());
    ESP_LOGI(TAG, "Núcleos CPU: %d | Flash: %lu MB",
             chip_info.cores,
             static_cast<unsigned long>(flash_size / (1024 * 1024)));

    BlinkOrHeartbeat app("ESP32-Core");

    while (true) {
        app.tick();
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
