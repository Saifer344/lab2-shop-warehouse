#pragma once
#include "Clothing.h"

class TShirt : public Clothing {
public:
    TShirt(const string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Clothing(name, price, quantity, weight) {}

    TShirt(int id, const string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Clothing(id, name, price, quantity, weight) {}

    unique_ptr<Product> clone() const {
        return make_unique<TShirt>(
            id_, name_, price_, quantity_, weight_);
    }

    void show() const {
        cout << "ID: " << id_ << " | TShirt: " << name_ << " | Price: " << price_.getValue() << " | Quantity: " << quantity_.getValue() << " | Weight: " << weight_.getValue() << " | Category: " << category_ << endl;
    }
};