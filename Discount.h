#pragma once
#include <string>
#include <memory>
#include "Price.h"

using namespace std;

class Order;

class Discount {
public:
    virtual ~Discount() = default;

    virtual string apply(Order& order) = 0;

    virtual string getName() const = 0;
    virtual unique_ptr<Discount> clone() const = 0;
};
