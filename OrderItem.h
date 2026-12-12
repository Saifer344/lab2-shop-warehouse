#pragma once
#include <string>
#include <iostream>
#include "Price.h"
#include "Quantity.h"
#include "Weight.h"

using namespace std;

class OrderItem {
private:
    int productId_;
    string name_;
    Price unitPrice_;
    Weight unitWeight_;
    Quantity quantity_;

public:
    OrderItem(int productId, const string& name,
              const Price& unitPrice, const Weight& unitWeight,
              const Quantity& quantity)
        : productId_(productId),
          name_(name),
          unitPrice_(unitPrice),
          unitWeight_(unitWeight),
          quantity_(quantity) {
        if (quantity.getValue() <= 0) {
            throw invalid_argument("Order item quantity must be positive");
        }
    }

    int getProductId() const { return productId_; }
    const string& getName() const { return name_; }
    Price getUnitPrice() const { return unitPrice_; }
    Weight getUnitWeight() const { return unitWeight_; }
    Quantity getQuantity() const { return quantity_; }

    Price getLineTotal() const {
        return Price(unitPrice_.getValue() * quantity_.getValue());
    }

    Weight getLineWeight() const {
        return Weight(unitWeight_.getValue() * quantity_.getValue());
    }

    void show() const {
        cout << "  Item: " << name_
             << " | ID: " << productId_
             << " | Qty: " << quantity_.getValue()
             << " | Unit price: " << unitPrice_.getValue()
             << " | Line total: " << getLineTotal().getValue()
             << " | Weight: " << getLineWeight().getValue()
             << endl;
    }
};
