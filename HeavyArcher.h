#pragma once

#include <memory>
#include <string>
#include "Unit.h"

class HeavyArcher : public Unit {

public:

	HeavyArcher() :
		Unit(100, 30, 30, 12, 4, DamageType::Physical, 20, 3) {
	}

	UnitType unitType() const override {
		return UnitType::Heavy;
	}

	std::unique_ptr <Unit> clone() const override {
		return std::make_unique<HeavyArcher>(*this);
	}

	std::string typeName() const override {
		return "HeavyArcher";
	}

};