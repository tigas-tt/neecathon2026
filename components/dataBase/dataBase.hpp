#pragma once

#include <string>
#include <unordered_map>
#include "esp_log.h"

class Item {
public:
    void set_obg()   { obg_ = true; }
    void reset_obg() { obg_ = false; }
    bool obg() const { return obg_; }

private:
    bool obg_ = false;
};

class Database {
public:
    // Returns false if the user already exists.
    bool add_user(const std::string& user) {
		ESP_LOGI("DB", "adding user %s", user.c_str());
        return users_.try_emplace(user).second;
    }

    // Returns false if the user doesn't exist, or the item is already there.
    bool add_item(const std::string& user, const std::string& item) {
        auto user_it = users_.find(user);
        if (user_it == users_.end()) {
            return false;
        }

		ESP_LOGI("DB", "user %s found, adding item %s", user.c_str(), item.c_str());
        return user_it->second.try_emplace(item).second;
    }

    // Returns nullptr if the user or item doesn't exist.
    Item* get_item(const std::string& user, const std::string& item) {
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

private:
    std::unordered_map<std::string,
        std::unordered_map<std::string, Item>> users_;
};

