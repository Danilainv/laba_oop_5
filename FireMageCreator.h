#pragma once

#include "UnitCreator.h"
#include "FireMage.h"

class FireMageCreator : public UnitCreator {
public:
	std::unique_ptr<Unit> createUnit() const override {
		return std::make_unique<FireMage>();
	}
};