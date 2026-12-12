#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

class Weight {
private:
	double value;
public:
	Weight() : value(0.0) {}

	Weight(double val) {
		if (val < 0) {
			throw invalid_argument("Weight can't be negative");
		}
		value = val;
	}
	double getValue() const {
		return value;
	}
	void setValue(double newVal) {
		if (newVal < 0) {
			throw invalid_argument("Weight can't be negative");
		}
		value = newVal;
	}
};