#pragma once

#include "Unit.h"

class UnitCreator {
	public :
		virtual std::unique_ptr<Unit> createUnit() const = 0;
		virtual ~UnitCreator() = default;
};