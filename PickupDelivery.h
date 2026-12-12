#pragma once
#include "Delivery.h"
#include "Order.h"

class PickupDelivery : public Delivery {
public:
    Price getCost(const Order& order) const override {
        return Price(0);
    }

    bool isAvailable(const Order& order) const override {
        return true;
    }

    string getEstimatedTime() const override {
        return "1-3 days";
    }

    string getName() const override {
        return "Pickup";
    }

    unique_ptr<Delivery> clone() const override {
        return make_unique<PickupDelivery>();
    }
};
