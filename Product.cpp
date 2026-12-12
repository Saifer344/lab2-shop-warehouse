#include "Product.h"
#include "Warehouse.h"

int Product::nextId_ = 1;

Product::Product(const string& name, const Price& price, const Quantity& quantity, const Weight& weight, const string& category) {
    id_ = nextId_++;
    name_ = name;
    price_ = price;
    quantity_ = quantity;
    weight_ = weight;
    category_ = category;
}

Product::Product(int id, const string& name, const Price& price, const Quantity& quantity, const Weight& weight, const string& category) {
    if (id <= 0) {
        throw invalid_argument("Invalid product ID");
    }

    id_ = id;
    name_ = name;
    price_ = price;
    quantity_ = quantity;
    weight_ = weight;

    category_ = category;

    if (id >= nextId_) {
        nextId_ = id + 1;
    }
}

int Product::getId() const {
    return id_;
}

string Product::getName() const {
    return name_;
}

Price Product::getPrice() const {
    return price_;
}

Quantity Product::getQuantity() const {
    return quantity_;
}

Weight Product::getWeight() const {
    return weight_;
}

string Product::getCategory() const {
    return category_;
}

void Product::changeQuantity(int delta) {
    quantity_.change(delta);
}

void Product::setPrice(const Price& newPrice) {
    price_ = newPrice;
}

void Product::transferTo(Warehouse& other) {
    other.addProduct(clone());
}