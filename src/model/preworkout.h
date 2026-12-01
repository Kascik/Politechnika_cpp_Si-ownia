//
// Created by tomas on 1.12.2026.
//

#ifndef SHOP_PREWORKOUT_H
#define SHOP_PREWORKOUT_H

#endif //SHOP_PREWORKOUT_H


#pragma once
#include "model/product.h"

class PreWorkout : public Product {
    int weightG_;
    int servingG_;
    int caffeineMg_; // kofeina w mg na jedną porcję

public:
    PreWorkout(int id, std::string name, std::string brand, int priceGr, int stock,
               int weightG, int servingG, int caffeineMg)
        : Product(id, std::move(name), std::move(brand), priceGr, stock),
          weightG_(weightG), servingG_(servingG), caffeineMg_(caffeineMg) {
    }

    std::string typeName() const override { return "Przedtreningówka"; }

    int servings() const override { return servingG_ > 0 ? weightG_ / servingG_ : 0; }

    std::string details() const override {
        return "kofeina: " + std::to_string(caffeineMg_) + " mg/porcję | " +
               std::to_string(weightG_) + " g | porcja " + std::to_string(servingG_) + " g";
    }

    std::string warning() const override {
        if (caffeineMg_ >= 200) {
            return "Wysoka zawartość kofeiny (" + std::to_string(caffeineMg_) +
                   " mg w porcji). Nie dla osób wrażliwych na kofeinę.";
        }
        return "";
    }

    std::string toFile() const override {
        return "PREWORKOUT;" + baseToFile() + ";" + std::to_string(weightG_) + ";" +
               std::to_string(servingG_) + ";" + std::to_string(caffeineMg_);
    }
};
