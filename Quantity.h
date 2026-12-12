#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

class Quantity {
private:
	int value;
public:
	Quantity() : value(0) {}

	Quantity(int val) {
		if (val < 0) {
			throw invalid_argument("Quantity can't be negative");
		}
		value = val;
	}
	int getValue() const {
		return value;
	}
	void setValue(int newVal) {
		if (newVal < 0) {
			throw invalid_argument("Quantity can't be negative");
		}
		value = newVal;
	}
	void change(int delta) {
		if (value + delta < 0) {
			throw invalid_argument("Not enough products");
		}
		value += delta;
	}
};