#pragma once
#include <string>
#include <memory>
#include "Price.h"
#include "Weight.h"

using namespace std;

class Order;

class Delivery {
public:
    virtual ~Delivery() = default;

    virtual Price getCost(const Order& order) const = 0;
    virtual bool isAvailable(const Order& order) const = 0;
    virtual string getEstimatedTime() const = 0;
    virtual string getName() const = 0;
    virtual unique_ptr<Delivery> clone() const = 0;
};
