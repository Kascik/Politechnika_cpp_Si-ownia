#pragma once
#include <memory>
#include <string>

#include "utils.h"


class Product {
protected:
    int id;
    std::string name;
    double price;
    int stock; // ile sztuk na magazynie

    std::string baseToFile() const {
        return std::to_string(id) + ";" + name + ";" + number(price) + ";" + std::to_string(stock);
    }

public:
    Product(int id, const std::string &name, double price, int stock)
        : id(id), name(name), price(price), stock(stock) {
    }

    virtual ~Product() {
    }

    virtual std::string typeName() const = 0;

    virtual int servings() const = 0; // ile porcji jest w opakowaniu
    virtual std::string toFile() const = 0;

    virtual std::string warning() const { return ""; }


    double pricePerServing() const { return servings() > 0 ? price / servings() : price; }

    int getId() const { return id; }
    const std::string &getName() const { return name; }
    double getPrice() const { return price; }
    int getStock() const { return stock; }

    bool takeFromStock(int quantity) {
        if (quantity <= 0 || quantity > stock) return false;
        stock -= quantity;
        return true;
    }

    void addToStock(int quantity) {
        if (quantity > 0) stock += quantity;
    }
};

class Protein : public Product {
    int weightG;
    int servingG;

public:
    Protein(int id, const std::string &name, double price, int stock, int weightG, int servingG)
        : Product(id, name, price, stock), weightG(weightG), servingG(servingG) {
    }

    std::string typeName() const override { return "Białko"; }
    int servings() const override { return weightG / servingG; }

    std::string toFile() const override {
        return "PROTEIN;" + baseToFile() + ";" + std::to_string(weightG) + ";" + std::to_string(servingG);
    }
};

class Vitamin : public Product {
    int tablets; // ile tabletek w opakowaniu
    int tabletsPerServing; // ile tabletek to jedna porcja
public:
    Vitamin(int id, const std::string &name, double price, int stock, int tablets, int tabletsPerServing)
        : Product(id, name, price, stock), tablets(tablets), tabletsPerServing(tabletsPerServing) {
    }

    std::string typeName() const override { return "Witaminy"; }
    int servings() const override { return tablets / tabletsPerServing; }

    std::string toFile() const override {
        return "VITAMIN;" + baseToFile() + ";" + std::to_string(tablets) + ";" + std::to_string(tabletsPerServing);
    }
};

class PreWorkout : public Product {
    int servingsInPack;
    int caffeineMg; // kofeina w mg na porcję
public:
    PreWorkout(int id, const std::string &name, double price, int stock, int servingsInPack, int caffeineMg)
        : Product(id, name, price, stock), servingsInPack(servingsInPack), caffeineMg(caffeineMg) {
    }

    std::string typeName() const override { return "Przedtreningówka"; }
    int servings() const override { return servingsInPack; }

    std::string warning() const override {
        if (caffeineMg >= 200) return "Dużo kofeiny: " + std::to_string(caffeineMg) + " mg/porcję";
        return "";
    }

    std::string toFile() const override {
        return "PREWORKOUT;" + baseToFile() + ";" + std::to_string(servingsInPack) + ";" + std::to_string(caffeineMg);
    }
};

inline std::unique_ptr<Product> createProduct(const std::string &type, int id, const std::string &name,
                                              double price, int stock, int field1, int field2) {
    if (id <= 0 || !validText(name) || price < 0 || stock < 0 || field1 <= 0 || field2 < 0) return nullptr;

    if (type == "PROTEIN" && field2 > 0) return std::make_unique<Protein>(id, name, price, stock, field1, field2);
    if (type == "VITAMIN" && field2 > 0) return std::make_unique<Vitamin>(id, name, price, stock, field1, field2);
    if (type == "PREWORKOUT") return std::make_unique<PreWorkout>(id, name, price, stock, field1, field2);
    return nullptr;
}
