#pragma once

#include <memory>
#include <string>
#include "Unit.h"

class Knight : public Unit{

	public:

		Knight() :
			Unit(100, 50, 50, 20, 1, DamageType::Physical, 40, 4) { }

		UnitType unitType() const override {
			return UnitType::Heavy;
		}

		std::unique_ptr <Unit> clone() const override {
			return std::make_unique<Knight>(*this);
		}

		std::string typeName() const override {
			return "Knight";
		}

};