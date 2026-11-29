#ifndef DATA_BASE_H
#define DATA_BASE_H

#include <string>
#include <map>

class Item {
public:
    void set_obg();
    void reset_obg();
    bool obg();
private:
    bool obg_ = false;
};

class Database {
public:
    using user = std::map<std::string, Item>;

    // Returns false if the user already exists.
    bool add_user(const std::string& user);

    // Returns false if the user doesn't exist, or the item is already there.
    bool add_item(const std::string& user, const std::string& item);

    // Returns nullptr if the user or item doesn't exist.
    Item* get_item(const std::string& user, const std::string& item);

private:
    std::map<std::string,user> users_;
};

#endif
