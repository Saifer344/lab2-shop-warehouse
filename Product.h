#pragma once
#include <iostream>
#include <string>
#include <memory>
#include "Price.h"
#include "Quantity.h"
#include "Weight.h"
using namespace std;

class Warehouse;

class Product {
protected:
	int id_;
	string name_;
	Price price_;
	Quantity quantity_;
	Weight weight_;
	string category_;
	static int nextId_;
public:
    Product(const string& name, const Price& price, const Quantity& quantity, const Weight& weight, const string& category);

    Product(int id, const string& name, const Price& price, const Quantity& quantity, const Weight& weight, const string& category);

    virtual ~Product() = default;

    int getId() const;
    string getName() const;
    Price getPrice() const;
    Quantity getQuantity() const;
    Weight getWeight() const;
    string getCategory() const;

    void changeQuantity(int delta);
    void setPrice(const Price& newPrice);

    virtual unique_ptr<Product> clone() const = 0;

    void transferTo(Warehouse& other);

    virtual void show() const = 0;
};
