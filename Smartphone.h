#pragma once
#include "Electronics.h"

class Smartphone : public Electronics {
public:
    Smartphone(const string& name, const Price& price,const Quantity& quantity, const Weight& weight): Electronics(name, price, quantity, weight) {}

    Smartphone(int id, const string& name, const Price& price, const Quantity& quantity, const Weight& weight): Electronics(id, name, price, quantity, weight) {}

    unique_ptr<Product> clone() const {
        return make_unique<Smartphone>(
            id_, name_, price_, quantity_, weight_);
    }

    void show() const {
        cout << "ID: " << id_ << " | Smartphone: " << name_ << " | Price: " << price_.getValue() << " | Quantity: " << quantity_.getValue() << " | Weight: " << weight_.getValue() << " | Category: " << category_ << endl;
    }
};