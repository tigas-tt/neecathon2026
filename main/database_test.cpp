#include "dataBase.hpp"
#include "esp_log.h"

static const char* TAG = "database_example";

extern "C" void app_main(void)
{
    Database db;

    db.add_user("alice");

    if (!db.add_item("alice", "favorite_color")) {
        ESP_LOGE(TAG, "Could not add item");
        return;
    }

    Item* item = db.get_item("alice", "favorite_color");
    if (item == nullptr) {
        ESP_LOGE(TAG, "Could not find item");
        return;
    }

    item->set_obg();
    ESP_LOGI(TAG, "obg is %s", item->obg() ? "true" : "false");

    item->reset_obg();
    ESP_LOGI(TAG, "After reset, obg is %s",
             item->obg() ? "true" : "false");
}
