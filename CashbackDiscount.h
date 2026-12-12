#pragma once
#include "Discount.h"
#include "Order.h"

class CashbackDiscount : public Discount {
private:
    int percent_;

public:
    explicit CashbackDiscount(int percent) : percent_(percent) {
        if (percent < 0 || percent > 100) {
            throw invalid_argument("Percent must be in [0, 100]");
        }
    }

    string apply(Order& order) override {
        Price afterDiscount = order.getGoodsTotalAfterDiscount();
        long long cashback = (static_cast<long long>(afterDiscount.getValue()) * percent_) / 100;
        order.addCashback(Price(static_cast<int>(cashback)));
        return "Cashback " + to_string(percent_) + "% (" +
               to_string(cashback) + " kopecks) added to bonus account";
    }

    string getName() const override {
        return "Cashback " + to_string(percent_) + "%";
    }

    unique_ptr<Discount> clone() const override {
        return make_unique<CashbackDiscount>(percent_);
    }
};
