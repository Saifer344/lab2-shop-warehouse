#pragma once
#include <vector>
#include <string>
#include <memory>
#include <stdexcept>
#include <iostream>
#include <algorithm>
#include "OrderItem.h"
#include "OrderStatus.h"
#include "Price.h"
#include "Weight.h"
#include "Delivery.h"
#include "Discount.h"
#include "OrderObserver.h"

using namespace std;

class Order {
private:
    int id_;
    string clientName_;
    vector<OrderItem> items_;
    vector<OrderItem> giftItems_;
    OrderStatus status_;
    unique_ptr<Delivery> delivery_;
    vector<unique_ptr<Discount>> discounts_;

    Price goodsDiscount_;
    Price cashbackAmount_;
    bool freeDelivery_;
    bool discountsApplied_;

    vector<OrderObserver*> observers_;

    static int nextId_;

    void notify(OrderStatus oldStatus, OrderStatus newStatus) {
        for (auto* obs : observers_) {
            if (obs) {
                obs->onStatusChanged(*this, oldStatus, newStatus);
            }
        }
    }

public:
    Order(const string& clientName)
        : id_(nextId_++),
          clientName_(clientName),
          status_(OrderStatus::Pending),
          goodsDiscount_(0),
          cashbackAmount_(0),
          freeDelivery_(false),
          discountsApplied_(false) {
        if (clientName.empty()) {
            throw invalid_argument("Client name cannot be empty");
        }
    }

    int getId() const { return id_; }
    const string& getClientName() const { return clientName_; }
    OrderStatus getStatus() const { return status_; }

    void addItem(const OrderItem& item) {
        if (status_ != OrderStatus::Pending) {
            throw logic_error("Cannot add items after order left Pending");
        }
        items_.push_back(item);
    }

    void addGiftItem(const OrderItem& gift) {
        giftItems_.push_back(gift);
    }

    const vector<OrderItem>& getItems() const { return items_; }
    const vector<OrderItem>& getGiftItems() const { return giftItems_; }

    void setDelivery(unique_ptr<Delivery> delivery) {
        if (status_ != OrderStatus::Pending) {
            throw logic_error("Cannot change delivery after order left Pending");
        }
        delivery_ = move(delivery);
    }

    const Delivery* getDelivery() const { return delivery_.get(); }

    void applyDiscount(unique_ptr<Discount> discount) {
        if (status_ != OrderStatus::Pending) {
            throw logic_error("Cannot apply discounts after order left Pending");
        }
        if (!discount) {
            throw invalid_argument("Discount cannot be null");
        }
        discounts_.push_back(move(discount));
    }

    void setGoodsDiscount(const Price& d) { goodsDiscount_ = d; }
    void addCashback(const Price& c) {
        cashbackAmount_ = Price(cashbackAmount_.getValue() + c.getValue());
    }
    void setFreeDelivery(bool v) { freeDelivery_ = v; }

    void recalculateDiscounts() {
        if (discountsApplied_) {
            return;
        }
        goodsDiscount_ = Price(0);
        cashbackAmount_ = Price(0);
        freeDelivery_ = false;
        giftItems_.clear();

        for (auto& d : discounts_) {
            d->apply(*this);
        }
        discountsApplied_ = true;
    }

    Price getGoodsTotal() const {
        int sum = 0;
        for (const auto& item : items_) {
            sum += item.getLineTotal().getValue();
        }
        return Price(sum);
    }

    Price getGoodsTotalAfterDiscount() const {
        int after = getGoodsTotal().getValue() - goodsDiscount_.getValue();
        if (after < 0) after = 0;
        return Price(after);
    }

    Price getDeliveryCost() const {
        if (!delivery_) {
            return Price(0);
        }
        if (freeDelivery_) {
            return Price(0);
        }
        return delivery_->getCost(*this);
    }

    Price getTotal() const {
        return Price(getGoodsTotalAfterDiscount().getValue() + getDeliveryCost().getValue());
    }

    Weight getTotalWeight() const {
        double w = 0.0;
        for (const auto& item : items_) {
            w += item.getLineWeight().getValue();
        }
        return Weight(w);
    }

    Price getCashback() const { return cashbackAmount_; }
    Price getGoodsDiscount() const { return goodsDiscount_; }
    bool isFreeDelivery() const { return freeDelivery_; }

    void setStatus(OrderStatus newStatus) {
        if (status_ == newStatus) {
            return;
        }

        bool allowed = false;
        switch (status_) {
            case OrderStatus::Pending:
                allowed = (newStatus == OrderStatus::Paid ||
                           newStatus == OrderStatus::Cancelled);
                break;
            case OrderStatus::Paid:
                allowed = (newStatus == OrderStatus::Shipped ||
                           newStatus == OrderStatus::Cancelled);
                break;
            case OrderStatus::Shipped:
                allowed = (newStatus == OrderStatus::Delivered);
                break;
            case OrderStatus::Delivered:
            case OrderStatus::Cancelled:
                allowed = false;
                break;
        }

        if (!allowed) {
            throw logic_error("Invalid status transition from " +
                              orderStatusToString(status_) + " to " +
                              orderStatusToString(newStatus));
        }

        OrderStatus old = status_;
        status_ = newStatus;
        notify(old, newStatus);
    }

    void pay() {
        if (status_ != OrderStatus::Pending) {
            throw logic_error("Only Pending order can be paid");
        }
        recalculateDiscounts();
        setStatus(OrderStatus::Paid);
    }

    void ship() {
        setStatus(OrderStatus::Shipped);
    }

    void deliver() {
        setStatus(OrderStatus::Delivered);
    }

    void cancel() {
        if (status_ == OrderStatus::Shipped ||
            status_ == OrderStatus::Delivered) {
            throw logic_error("Cannot cancel after shipping");
        }
        setStatus(OrderStatus::Cancelled);
    }

    void subscribe(OrderObserver* observer) {
        if (!observer) return;
        for (auto* o : observers_) {
            if (o == observer) return;
        }
        observers_.push_back(observer);
    }

    void unsubscribe(OrderObserver* observer) {
        observers_.erase(
            remove(observers_.begin(), observers_.end(), observer),
            observers_.end());
    }

    void show() const {
        cout << "===== Order #" << id_ << " =====" << endl;
        cout << "Client: " << clientName_ << endl;
        cout << "Status: " << orderStatusToString(status_) << endl;
        cout << "Items:" << endl;
        for (const auto& item : items_) {
            item.show();
        }
        if (!giftItems_.empty()) {
            cout << "Gifts:" << endl;
            for (const auto& g : giftItems_) {
                g.show();
            }
        }
        cout << "Goods total: " << getGoodsTotal().getValue() << endl;
        cout << "Goods discount: " << goodsDiscount_.getValue() << endl;
        cout << "After discount: " << getGoodsTotalAfterDiscount().getValue() << endl;
        if (delivery_) {
            cout << "Delivery: " << delivery_->getName()
                 << " (" << delivery_->getEstimatedTime() << ")"
                 << " cost: " << getDeliveryCost().getValue() << endl;
        } else {
            cout << "Delivery: not set" << endl;
        }
        cout << "Cashback: " << cashbackAmount_.getValue() << endl;
        cout << "TOTAL TO PAY: " << getTotal().getValue() << endl;
        cout << "Total weight: " << getTotalWeight().getValue() << " kg" << endl;
        cout << "========================" << endl;
    }
};
