#pragma once
#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>
#include <stdexcept>
#include "Product.h"

using namespace std;

class WarehouseIterator {
private:
    vector<unique_ptr<Product>>::iterator current_;

public:
    WarehouseIterator(vector<unique_ptr<Product>>::iterator current)
        : current_(current) {
    }

    Product& operator*() const {
        return **current_;
    }

    Product* operator->() const {
        return current_->get();
    }

    WarehouseIterator& operator++() {
        ++current_;
        return *this;
    }

    bool operator!=(const WarehouseIterator& other) const {
        return current_ != other.current_;
    }

    bool operator==(const WarehouseIterator& other) const {
        return current_ == other.current_;
    }
};

class ConstWarehouseIterator {
private:
    vector<unique_ptr<Product>>::const_iterator current_;

public:
    ConstWarehouseIterator(
        vector<unique_ptr<Product>>::const_iterator current)
        : current_(current) {
    }

    const Product& operator*() const {
        return **current_;
    }

    const Product* operator->() const {
        return current_->get();
    }

    ConstWarehouseIterator& operator++() {
        ++current_;
        return *this;
    }

    bool operator!=(const ConstWarehouseIterator& other) const {
        return current_ != other.current_;
    }

    bool operator==(const ConstWarehouseIterator& other) const {
        return current_ == other.current_;
    }
};

class Warehouse {
private:
    vector<unique_ptr<Product>> products_;
    size_t maxSize_;

public:
    Warehouse(size_t maxSize);

    Warehouse(const Warehouse& other);
    Warehouse& operator=(const Warehouse& other);

    Warehouse(Warehouse&& other) noexcept;
    Warehouse& operator=(Warehouse&& other) noexcept;

    ~Warehouse() = default;

    void addProduct(unique_ptr<Product> product);

    bool removeById(int id);
    bool removeByIndex(size_t index);

    Product* findById(int id);
    const Product* findById(int id) const;

    vector<Product*> findByCategory(const string& category);
    vector<Product*> findByPrice(const Price& price);

    void transferById(int id, Warehouse& other);

    size_t getSize() const;
    size_t getMaxSize() const;

    WarehouseIterator begin();
    WarehouseIterator end();

    ConstWarehouseIterator begin() const;
    ConstWarehouseIterator end() const;
};