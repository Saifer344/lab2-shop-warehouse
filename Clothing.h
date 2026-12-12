#pragma once
#include "Product.h"

class Clothing : public Product {
public:
	Clothing(const string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Product(name, price, quantity, weight, "clothing") {}

	Clothing(int id, const string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Product(id, name, price, quantity, weight, "clothing") {}
};