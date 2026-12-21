#pragma once
#include "enumTerrainType.h"
#include "StatusEffects.h"
#include "enumUnitType.h"
#include <vector>



class Terrain {

public:

	virtual ~Terrain() = default;

	virtual std::unique_ptr <Terrain> clone() const = 0;

	virtual TerrainType terrainName() const = 0;

	virtual int tryEnter(UnitType type, bool isFlying) const {
		if (!isPassable(type, isFlying)) return 0;
		return getMovementCostMultiplier(type, isFlying);
	}

	virtual bool isPassable(UnitType type, bool isFlying) const {
		return true;
	}

	virtual int getEvasionBonus(int range) const {
		return 0;
	}

	virtual float getMovementCostMultiplier(UnitType type, bool isFlying) const {
		return 1.0;
	}

	virtual std::vector<std::unique_ptr<StatusEffect>> createTileEffect(UnitType type, bool isFlying) const {
		return {};
	}

};