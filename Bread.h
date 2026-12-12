#pragma once
#include "Food.h"

class Bread : public Food {
public:
    Bread(const string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Food(name, price, quantity, weight) {}

    Bread(int id, const string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Food(id, name, price, quantity, weight) {}

    unique_ptr<Product> clone() const {
        return make_unique<Bread>(
            id_, name_, price_, quantity_, weight_);
    }

    void show() const {
        cout << "ID: " << id_ << " | Bread: " << name_ << " | Price: " << price_.getValue() << " | Quantity: " << quantity_.getValue() << " | Weight: " << weight_.getValue() << " | Category: " << category_ << endl;
    }
};