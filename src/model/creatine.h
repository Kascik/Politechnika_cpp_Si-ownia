//
// Created by tomas on 1.12.2026.
//

#ifndef SHOP_CREATINE_H
#define SHOP_CREATINE_H

#endif //SHOP_CREATINE_H


#pragma once
#include "model/product.h"

class Creatine : public Product {
    int weightG_;
    int servingG_;
    std::string form_; //monohydrat, etc.

    public:
    Creatine(int id, std::string name, std::string brand, int priceGr, int stock, int weightG, int servingG, std::string form)
        : Product(id, std::move(name), std::move(brand), priceGr, stock), weightG_(weightG), servingG_(servingG), form_(std::move(form)) {}

    std::string typeName() const override { return "Kreatyna"; }

    int servings() const override { return servingG_ > 0 ? weightG_ / servingG_ : 0; }
    std::string details() const override {
        return "forma: " + form_ + "|" + std::to_string(weightG_) + " g | porcja" + std::to_string(servingG_) + " g";
    }

    std::string toFile() const override {
        return "CREATINE;" + baseToFile() + ";" + std::to_string((weightG_) + ";" + std::to_string(servingG_)) + ";" + form_;
    }
};
