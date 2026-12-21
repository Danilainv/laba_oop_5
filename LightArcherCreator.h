#pragma once

#include "UnitCreator.h"
#include "LightArcher.h"

class LightArcherCreator : public UnitCreator {
public:
	std::unique_ptr<Unit> createUnit() const override {
		return std::make_unique<LightArcher>();
	}
};