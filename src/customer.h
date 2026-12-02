#pragma once
#include <string>

class Customer {
    int id;
    std::string name;
    std::string surname;
    int discountPercent;

public:
    Customer(int id, const std::string &name, const std::string &surname, int discountPercent)
        : id(id), name(name), surname(surname), discountPercent(discountPercent) {
    }

    int getId() const { return id; }
    std::string fullName() const { return name + " " + surname; }
    int getDiscountPercent() const { return discountPercent; }

    std::string toFile() const {
        return std::to_string(id) + ";" + name + ";" + surname + ";" + std::to_string(discountPercent);
    }
};
