#include "data_base.hpp"
#include "esp_log.h"

void Item::set_obg() {
    this->obg_ = true;
}

void Item::reset_obg() {
    this->obg_ = false;
}

bool Item::obg() {
    return this->obg_;
}

bool Database::add_user(const std::string& user) {
    ESP_LOGI("DB", "adding user %s", user.c_str());
    return this->users_.try_emplace(user).second;
}

bool Database::add_item(const std::string& user, const std::string& item) {
    auto user_it = users_.find(user);
    if (user_it == users_.end()) {
        return false;
    }

	ESP_LOGI("DB", "user %s found, adding item %s", user.c_str(), item.c_str());
    return user_it->second.try_emplace(item).second;
}

Item *Database::get_item(const std::string& user, const std::string& item) {
    auto user_it = users_.find(user);
    if (user_it == users_.end()) {
        return nullptr;
    }

    auto item_it = user_it->second.find(item);
    if (item_it == user_it->second.end()) {
        return nullptr;
    }

    return &item_it->second;
}
