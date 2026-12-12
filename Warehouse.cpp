#include "Warehouse.h"

Warehouse::Warehouse(size_t maxSize) {
    if (maxSize == 0) {
        throw invalid_argument("Warehouse size can't be zero");
    }

    maxSize_ = maxSize;
}

Warehouse::Warehouse(const Warehouse& other) {
    maxSize_ = other.maxSize_;

    for (int i = 0; i < other.products_.size(); i++) {
        products_.push_back(other.products_[i]->clone());
    }
}

Warehouse& Warehouse::operator=(const Warehouse& other) {
    if (this == &other) {
        return *this;
    }

    vector<unique_ptr<Product>> temp;

    for (int i = 0; i < other.products_.size(); i++) {
        temp.push_back(other.products_[i]->clone());
    }

    products_ = move(temp);
    maxSize_ = other.maxSize_;

    return *this;
}

Warehouse::Warehouse(Warehouse&& other) noexcept {
    products_ = move(other.products_);
    maxSize_ = other.maxSize_;

    other.maxSize_ = 0;
}

Warehouse& Warehouse::operator=(Warehouse&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    products_ = move(other.products_);
    maxSize_ = other.maxSize_;

    other.maxSize_ = 0;

    return *this;
}

void Warehouse::addProduct(unique_ptr<Product> product) {
    if (product == nullptr) {
        throw invalid_argument("Product can't be null");
    }

    if (products_.size() >= maxSize_) {
        throw overflow_error("Warehouse is full");
    }

    if (findById(product->getId()) != nullptr) {
        throw invalid_argument("Product ID already exists");
    }

    products_.push_back(move(product));
}

bool Warehouse::removeById(int id) {
    for (int i = 0; i < products_.size(); i++) {
        if (products_[i]->getId() == id) {
            products_.erase(products_.begin() + i);
            return true;
        }
    }

    return false;
}

bool Warehouse::removeByIndex(size_t index) {
    if (index >= products_.size()) {
        return false;
    }

    products_.erase(products_.begin() + index);
    return true;
}

Product* Warehouse::findById(int id) {
    for (int i = 0; i < products_.size(); i++) {
        if (products_[i]->getId() == id) {
            return products_[i].get();
        }
    }

    return nullptr;
}

const Product* Warehouse::findById(int id) const {
    for (int i = 0; i < products_.size(); i++) {
        if (products_[i]->getId() == id) {
            return products_[i].get();
        }
    }

    return nullptr;
}

vector<Product*> Warehouse::findByCategory(const string& category) {
    vector<Product*> result;

    for (int i = 0; i < products_.size(); i++) {
        if (products_[i]->getCategory() == category) {
            result.push_back(products_[i].get());
        }
    }

    return result;
}

vector<Product*> Warehouse::findByPrice(const Price& price) {
    vector<Product*> result;

    for (int i = 0; i < products_.size(); i++) {
        if (products_[i]->getPrice().getValue() == price.getValue()) {
            result.push_back(products_[i].get());
        }
    }

    return result;
}

void Warehouse::transferById(int id, Warehouse& other) {
    if (this == &other) {
        throw invalid_argument("Can't transfer to the same warehouse");
    }

    Product* product = findById(id);

    if (product == nullptr) {
        throw invalid_argument("Product not found");
    }

    other.addProduct(product->clone());
    removeById(id);
}

size_t Warehouse::getSize() const {
    return products_.size();
}

size_t Warehouse::getMaxSize() const {
    return maxSize_;
}

WarehouseIterator Warehouse::begin() {
    return WarehouseIterator(products_.begin());
}

WarehouseIterator Warehouse::end() {
    return WarehouseIterator(products_.end());
}

ConstWarehouseIterator Warehouse::begin() const {
    return ConstWarehouseIterator(products_.begin());
}

ConstWarehouseIterator Warehouse::end() const {
    return ConstWarehouseIterator(products_.end());
}