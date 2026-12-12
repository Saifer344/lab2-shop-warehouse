#pragma once
#include "OrderStatus.h"

class Order;

class OrderObserver {
public:
    virtual ~OrderObserver() = default;
    virtual void onStatusChanged(const Order& order,
                                 OrderStatus oldStatus,
                                 OrderStatus newStatus) = 0;
};
