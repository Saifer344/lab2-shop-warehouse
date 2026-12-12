#pragma once
#include "Electronics.h"

class Laptop : public Electronics {
public:
    Laptop(const string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Electronics(name, price, quantity, weight) {}

    Laptop(int id, const string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Electronics(id, name, price, quantity, weight) {}

    unique_ptr<Product> clone() const {
        return make_unique<Laptop>(
            id_, name_, price_, quantity_, weight_);
    }

    void show() const {
        cout << "ID: " << id_ << " | Laptop: " << name_ << " | Price: " << price_.getValue() << " | Quantity: " << quantity_.getValue() << " | Weight: " << weight_.getValue() << " | Category: " << category_ << endl;
    }
};
