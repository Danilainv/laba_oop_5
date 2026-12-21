#pragma once

#include "UnitCreator.h"
#include "Spearman.h"

class SpearmanCreator : public UnitCreator {
public:
	std::unique_ptr<Unit> createUnit() const override {
		return std::make_unique<Spearman>();
	}
};