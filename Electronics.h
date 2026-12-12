#pragma once
#include "Product.h"

class Electronics : public Product {
public:
	Electronics(const string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Product(name, price, quantity, weight, "electronics") {}

	Electronics(int id, const string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Product(id, name, price, quantity, weight, "electronics") {}
};