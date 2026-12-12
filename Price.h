#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

class Price {
private:
	int value;
public:
	Price(int val = 0) {
		if (val < 0) {
			throw invalid_argument("Price can't be negative");
		}
		value = val;
	}
	int getValue() const {
		return value;
	}
	void setValue(int newVal) {
		if (newVal < 0) {
			throw invalid_argument("Price can't be negative");
		}
		value = newVal;
	}
};