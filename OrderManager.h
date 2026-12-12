#pragma once
#include <vector>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <stdexcept>
#include <iostream>
#include "Order.h"
#include "OrderObserver.h"

using namespace std;

class OrderManager : public OrderObserver {
private:
    vector<unique_ptr<Order>> orders_;
    size_t maxActivePerClient_;

    unordered_set<string> uniqueClients_;
    long long turnover_;
    unordered_map<string, int> activeCount_;

    bool isActiveStatus(OrderStatus s) const {
        return s == OrderStatus::Pending ||
               s == OrderStatus::Paid ||
               s == OrderStatus::Shipped;
    }

public:
    explicit OrderManager(size_t maxActivePerClient = 5)
        : maxActivePerClient_(maxActivePerClient),
          turnover_(0) {}

    Order& createOrder(const string& clientName) {
        int current = 0;
        auto it = activeCount_.find(clientName);
        if (it != activeCount_.end()) {
            current = it->second;
        }
        if (static_cast<size_t>(current) >= maxActivePerClient_) {
            throw runtime_error(
                "Client " + clientName + " already has maximum active orders (" +
                to_string(maxActivePerClient_) + ")");
        }

        auto order = make_unique<Order>(clientName);
        order->subscribe(this);
        Order& ref = *order;
        orders_.push_back(move(order));

        uniqueClients_.insert(clientName);
        activeCount_[clientName] = current + 1;

        return ref;
    }

    Order* findById(int id) {
        for (auto& o : orders_) {
            if (o->getId() == id) {
                return o.get();
            }
        }
        return nullptr;
    }

    const Order* findById(int id) const {
        for (const auto& o : orders_) {
            if (o->getId() == id) {
                return o.get();
            }
        }
        return nullptr;
    }

    size_t getOrderCount() const { return orders_.size(); }
    size_t getUniqueClients() const { return uniqueClients_.size(); }
    long long getTurnover() const { return turnover_; }

    void onStatusChanged(const Order& order,
                         OrderStatus oldStatus,
                         OrderStatus newStatus) override {
        const string& client = order.getClientName();

        bool wasActive = isActiveStatus(oldStatus);
        bool nowActive = isActiveStatus(newStatus);

        if (wasActive && !nowActive) {
            activeCount_[client]--;
            if (activeCount_[client] < 0) activeCount_[client] = 0;
        } else if (!wasActive && nowActive) {
            activeCount_[client]++;
        }

        if (newStatus == OrderStatus::Paid && oldStatus == OrderStatus::Pending) {
            turnover_ += order.getTotal().getValue();
            cout << "[OrderManager] Order #" << order.getId()
                 << " paid. Turnover now: " << turnover_ << endl;
        }
        else if (newStatus == OrderStatus::Cancelled && oldStatus == OrderStatus::Paid) {
            turnover_ -= order.getTotal().getValue();
            if (turnover_ < 0) turnover_ = 0;
            cout << "[OrderManager] Order #" << order.getId()
                 << " cancelled after payment. Turnover now: " << turnover_ << endl;
        }
        else {
            cout << "[OrderManager] Order #" << order.getId()
                 << " status: " << orderStatusToString(oldStatus)
                 << " -> " << orderStatusToString(newStatus) << endl;
        }
    }

    void showStatistics() const {
        cout << "===== OrderManager Statistics =====" << endl;
        cout << "Total orders: " << orders_.size() << endl;
        cout << "Unique clients: " << uniqueClients_.size() << endl;
        cout << "Turnover (kopecks): " << turnover_ << endl;
        cout << "Active orders per client:" << endl;
        for (const auto& p : activeCount_) {
            cout << "  " << p.first << ": " << p.second << endl;
        }
        cout << "===================================" << endl;
    }

    void showAllOrders() const {
        for (const auto& o : orders_) {
            o->show();
            cout << endl;
        }
    }
};
