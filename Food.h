#pragma once
#include "Product.h"

class Food : public Product {
public:
	Food(const string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Product(name, price, quantity, weight, "food") {}

	Food(int id, const string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Product(id, name, price, quantity, weight, "food") {}
};