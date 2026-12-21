#pragma once

#include "UnitCreator.h"
#include "Knight.h"

class KnightCreator : public UnitCreator {
	public:
		std::unique_ptr<Unit> createUnit() const override {
			return std::make_unique<Knight>();
		}
};