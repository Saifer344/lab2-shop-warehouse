#pragma once
#include "Delivery.h"
#include "Order.h"

class CourierDelivery : public Delivery {
public:
    Price getCost(const Order& order) const override {
        if (!isAvailable(order)) {
            throw runtime_error("Courier delivery is not available for this order");
        }
        return Price(50000);
    }

    bool isAvailable(const Order& order) const override {
        return order.getTotalWeight().getValue() <= 20.0;
    }

    string getEstimatedTime() const override {
        return "1-2 days";
    }

    string getName() const override {
        return "Courier";
    }

    unique_ptr<Delivery> clone() const override {
        return make_unique<CourierDelivery>();
    }
};
