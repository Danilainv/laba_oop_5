#pragma once

#include <memory>
#include <string>
#include "Unit.h"

class Valkyrie : public Unit {

public:

	Valkyrie() :
		Unit(80, 40, 40, 16, 1, DamageType::Physical, 20, 4) {
	}

	bool isFlying() const override {
		return true;
	}

	UnitType unitType() const override {
		return UnitType::Heavy;
	}

	std::unique_ptr <Unit> clone() const override {
		return std::make_unique<Valkyrie>(*this);
	}

	std::string typeName() const override {
		return "Valkyrie";
	}

};