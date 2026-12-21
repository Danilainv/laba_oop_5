#pragma once

#include <memory>
#include <string>
#include "Unit.h"

class LightArcher : public Unit {

public:


	LightArcher() :
		Unit(90, 20, 20, 14, 5, DamageType::Physical, 25, 5) {
	}

	UnitType unitType() const override {
		return UnitType::Light;
	}

	std::unique_ptr <Unit> clone() const override {
		return std::make_unique<LightArcher>(*this);
	}

	std::string typeName() const override {
		return "LightArcher";
	}

};