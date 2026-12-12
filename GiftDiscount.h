#pragma once
#include "Discount.h"
#include "Order.h"
#include "OrderItem.h"

class GiftDiscount : public Discount {
private:
    OrderItem giftItem_;
    bool applied_;

public:
    explicit GiftDiscount(const OrderItem& gift)
        : giftItem_(gift), applied_(false) {}

    string apply(Order& order) override {
        if (applied_) {
            return "Gift already added, skipped";
        }
        order.addGiftItem(giftItem_);
        applied_ = true;
        return "Gift added: " + giftItem_.getName();
    }

    string getName() const override {
        return "Gift: " + giftItem_.getName();
    }

    unique_ptr<Discount> clone() const override {
        auto copy = make_unique<GiftDiscount>(giftItem_);
        copy->applied_ = applied_;
        return copy;
    }
};
