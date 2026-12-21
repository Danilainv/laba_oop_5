#pragma once
#include "Terrain.h"

class ForestTerrain : public Terrain {

public:

	std::unique_ptr <Terrain> clone() const override {
		return std::make_unique <ForestTerrain>(*this);
	}


	TerrainType terrainName() const override {
		return TerrainType::Forest;
	}

	int getEvasionBonus(int range) const override {
		if (range > 2) return 20;
		else return 0;
	}

	float getMovementCostMultiplier(UnitType type, bool isFlying) const override {
		if (type == UnitType::Heavy) return 2.0;
		else return 1.0;
	}


};