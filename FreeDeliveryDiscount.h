#pragma once
#include "Discount.h"
#include "Order.h"

class FreeDeliveryDiscount : public Discount {
public:
    string apply(Order& order) override {
        order.setFreeDelivery(true);
        return "Free delivery applied";
    }

    string getName() const override {
        return "Free delivery";
    }

    unique_ptr<Discount> clone() const override {
        return make_unique<FreeDeliveryDiscount>();
    }
};
