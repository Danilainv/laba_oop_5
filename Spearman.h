#pragma once

#include <memory>
#include <string>
#include "Unit.h"

class Spearman : public Unit {

public:

	Spearman() :
		Unit(100, 30, 40, 16, 2, DamageType::Physical, 25, 4) {
	}

	UnitType unitType() const override {
		return UnitType::Heavy;
	}

	std::unique_ptr <Unit> clone() const override {
		return std::make_unique<Spearman>(*this);
	}

	std::string typeName() const override {
		return "Spearman";
	}

};