#pragma once

#include "UnitCreator.h"
#include "Warlock.h"

class WarlockCreator : public UnitCreator {
public:
	std::unique_ptr<Unit> createUnit() const override {
		return std::make_unique<Warlock>();
	}
};