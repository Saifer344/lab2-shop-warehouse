#pragma once
#include "Delivery.h"
#include "Order.h"

class PostDelivery : public Delivery {
public:
    Price getCost(const Order& order) const override {
        if (!isAvailable(order)) {
            throw runtime_error("Post delivery is not available for this order");
        }
        return Price(20000);
    }

    bool isAvailable(const Order& order) const override {
        return order.getTotalWeight().getValue() <= 10.0;
    }

    string getEstimatedTime() const override {
        return "5-10 days";
    }

    string getName() const override {
        return "Post";
    }

    unique_ptr<Delivery> clone() const override {
        return make_unique<PostDelivery>();
    }
};
