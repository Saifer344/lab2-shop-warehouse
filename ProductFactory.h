#pragma once
#include <iostream>
#include <memory>
#include <string>
#include "Product.h"
#include "Smartphone.h"
#include "Laptop.h"
#include "TShirt.h"
#include "Jacket.h"
#include "Milk.h"
#include "Bread.h"

using namespace std;

class ProductFactory {
public:
    virtual unique_ptr<Product> createProduct(
        int id,
        const string& name,
        const Price& price,
        const Quantity& quantity,
        const Weight& weight
    ) const = 0;

    virtual ~ProductFactory() = default;
};

class SmartphoneFactory : public ProductFactory {
public:
    unique_ptr<Product> createProduct(
        int id, const string& name,
        const Price& price, const Quantity& quantity,
        const Weight& weight
    ) const override {
        return make_unique<Smartphone>(
            id, name, price, quantity, weight);
    }
};

class LaptopFactory : public ProductFactory {
public:
    unique_ptr<Product> createProduct(
        int id, const string& name,
        const Price& price, const Quantity& quantity,
        const Weight& weight
    ) const override {
        return make_unique<Laptop>(
            id, name, price, quantity, weight);
    }
};

class TShirtFactory : public ProductFactory {
public:
    unique_ptr<Product> createProduct(
        int id, const string& name,
        const Price& price, const Quantity& quantity,
        const Weight& weight
    ) const override {
        return make_unique<TShirt>(
            id, name, price, quantity, weight);
    }
};

class JacketFactory : public ProductFactory {
public:
    unique_ptr<Product> createProduct(
        int id, const string& name,
        const Price& price, const Quantity& quantity,
        const Weight& weight
    ) const override {
        return make_unique<Jacket>(
            id, name, price, quantity, weight);
    }
};

class MilkFactory : public ProductFactory {
public:
    unique_ptr<Product> createProduct(
        int id, const string& name,
        const Price& price, const Quantity& quantity,
        const Weight& weight
    ) const override {
        return make_unique<Milk>(
            id, name, price, quantity, weight);
    }
};

class BreadFactory : public ProductFactory {
public:
    unique_ptr<Product> createProduct(
        int id, const string& name,
        const Price& price, const Quantity& quantity,
        const Weight& weight
    ) const override {
        return make_unique<Bread>(
            id, name, price, quantity, weight);
    }
};