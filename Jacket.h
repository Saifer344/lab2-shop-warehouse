#pragma once
#include "Clothing.h"

class Jacket : public Clothing {
public:
    Jacket(const string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Clothing(name, price, quantity, weight) {}

    Jacket(int id, const string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Clothing(id, name, price, quantity, weight) {}

    unique_ptr<Product> clone() const {
        return make_unique<Jacket>(
            id_, name_, price_, quantity_, weight_);
    }

    void show() const {
        cout << "ID: " << id_ << " | Jacket: " << name_ << " | Price: " << price_.getValue() << " | Quantity: " << quantity_.getValue() << " | Weight: " << weight_.getValue() << " | Category: " << category_ << endl;
    }
};