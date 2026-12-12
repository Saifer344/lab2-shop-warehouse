#pragma once
#include "Discount.h"
#include "Order.h"
#include "OrderItem.h"

class GiftDiscount : public Discount {
private:
    OrderItem giftItem_;

public:
    explicit GiftDiscount(const OrderItem& gift)
        : giftItem_(gift) {}

    string apply(Order& order) override {
        for (const auto& g : order.getGiftItems()) {
            if (g.getProductId() == giftItem_.getProductId()) {
                return "Gift already present, skipped";
            }
        }
        order.addGiftItem(giftItem_);
        return "Gift added: " + giftItem_.getName();
    }

    string getName() const override {
        return "Gift: " + giftItem_.getName();
    }

    unique_ptr<Discount> clone() const override {
        return make_unique<GiftDiscount>(giftItem_);
    }
};
