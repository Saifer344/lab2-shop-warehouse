#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include <functional>
#include <iostream>
#include "Delivery.h"
#include "Order.h"
#include "Price.h"

using namespace std;

using DeliveryLogSink = function<void(const string&)>;

class DeliveryProxy : public Delivery {
private:
    unique_ptr<Delivery> realDelivery_;
    DeliveryLogSink logSink_;

    struct CacheKey {
        string deliveryName;
        double weight;

        bool operator==(const CacheKey& other) const {
            return deliveryName == other.deliveryName &&
                   weight == other.weight;
        }
    };

    struct CacheKeyHash {
        size_t operator()(const CacheKey& k) const {
            return hash<string>()(k.deliveryName) ^
                   hash<double>()(k.weight);
        }
    };

    struct CacheEntry {
        Price cost;
        bool available;
    };

    mutable unordered_map<CacheKey, CacheEntry, CacheKeyHash> cache_;

    void log(const string& message) const {
        if (logSink_) {
            logSink_(message);
        } else {
            cout << "[DeliveryProxy] " << message << endl;
        }
    }

    CacheKey makeKey(const Order& order) const {
        return CacheKey{
            realDelivery_ ? realDelivery_->getName() : "none",
            order.getTotalWeight().getValue()
        };
    }

public:
    explicit DeliveryProxy(unique_ptr<Delivery> real,
                           DeliveryLogSink sink = nullptr)
        : realDelivery_(move(real)),
          logSink_(move(sink)) {
        if (!realDelivery_) {
            throw invalid_argument("Real delivery cannot be null");
        }
    }

    void setRealDelivery(unique_ptr<Delivery> real) {
        realDelivery_ = move(real);
        cache_.clear();
    }

    Price getCost(const Order& order) const override {
        CacheKey key = makeKey(order);

        auto it = cache_.find(key);
        if (it != cache_.end()) {
            if (!it->second.available) {
                log("REJECT (cache hit) for " + realDelivery_->getName() +
                    ", weight=" + to_string(key.weight));
                throw runtime_error("Delivery not available (cached)");
            }
            log("CACHE HIT for " + realDelivery_->getName() +
                ", weight=" + to_string(key.weight) +
                ", cost=" + to_string(it->second.cost.getValue()));
            return it->second.cost;
        }

        bool available = realDelivery_->isAvailable(order);
        if (!available) {
            cache_[key] = CacheEntry{Price(0), false};
            log("REJECT (calculated) for " + realDelivery_->getName() +
                ", weight=" + to_string(key.weight));
            throw runtime_error("Delivery not available");
        }

        Price cost = realDelivery_->getCost(order);
        cache_[key] = CacheEntry{cost, true};
        log("CALCULATED for " + realDelivery_->getName() +
            ", weight=" + to_string(key.weight) +
            ", cost=" + to_string(cost.getValue()));
        return cost;
    }

    bool isAvailable(const Order& order) const override {
        CacheKey key = makeKey(order);
        auto it = cache_.find(key);
        if (it != cache_.end()) {
            return it->second.available;
        }
        return realDelivery_->isAvailable(order);
    }

    string getEstimatedTime() const override {
        return realDelivery_->getEstimatedTime();
    }

    string getName() const override {
        return realDelivery_->getName() + " (Proxy)";
    }

    unique_ptr<Delivery> clone() const override {
        return make_unique<DeliveryProxy>(
            realDelivery_->clone(), logSink_);
    }

    void clearCache() {
        cache_.clear();
    }
};
