#pragma once
#include "Food.h"

class Milk : public Food {
public:
	Milk(const string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Food(name, price, quantity, weight) {}

	Milk(int id, const string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Food(id, name, price, quantity, weight) {}

    unique_ptr<Product> clone() const {
        return make_unique<Milk>(
            id_, name_, price_, quantity_, weight_);
    }

    void show() const {
        cout << "ID: " << id_ << " | Milk: " << name_ << " | Price: " << price_.getValue() << " | Quantity: " << quantity_.getValue() << " | Weight: " << weight_.getValue() << " | Category: " << category_ << endl;
    }
};