#pragma once

#include "UnitCreator.h"
#include "Valkyrie.h"

class ValkyrieCreator : public UnitCreator {
public:
	std::unique_ptr<Unit> createUnit() const override {
		return std::make_unique<Valkyrie>();
	}
};