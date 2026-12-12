#pragma once
#include "Discount.h"
#include "Order.h"

class PercentageDiscount : public Discount {
private:
    int percent_;

public:
    explicit PercentageDiscount(int percent) : percent_(percent) {
        if (percent < 0 || percent > 100) {
            throw invalid_argument("Percent must be in [0, 100]");
        }
    }

    string apply(Order& order) override {
        Price goods = order.getGoodsTotal();
        long long discountAmount = (static_cast<long long>(goods.getValue()) * percent_) / 100;
        order.setGoodsDiscount(Price(static_cast<int>(discountAmount)));
        return "Applied " + to_string(percent_) + "% discount on goods (" +
               to_string(discountAmount) + " kopecks)";
    }

    string getName() const override {
        return "Percentage " + to_string(percent_) + "%";
    }

    unique_ptr<Discount> clone() const override {
        return make_unique<PercentageDiscount>(percent_);
    }
};
