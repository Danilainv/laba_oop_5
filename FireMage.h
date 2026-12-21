#pragma once

#include <memory>
#include <string>
#include "Unit.h"

class FireMage : public Unit {

public:

	FireMage() :
		Unit(60, 0, 0, 40, 5, DamageType::Fire, 10, 4) {
	}

	UnitType unitType() const override {
		return UnitType::Light;
	}

	std::unique_ptr <Unit> clone() const override {
		return std::make_unique<FireMage>(*this);
	}

	std::string typeName() const override {
		return "FireMage";
	}

};