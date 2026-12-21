#pragma once

#include "UnitCreator.h"
#include "Priest.h"

class PriestCreator : public UnitCreator {
public:
	std::unique_ptr<Unit> createUnit() const override {
		return std::make_unique<Priest>();
	}
};