#pragma once

#include "UnitCreator.h"
#include "HeavyArcher.h"

class HeavyArcherCreator : public UnitCreator {
public:
	std::unique_ptr<Unit> createUnit() const override {
		return std::make_unique<HeavyArcher>();
	}
};