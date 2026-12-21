#pragma once
#include "Terrain.h"

class MountainTerrain : public Terrain {

public:

	std::unique_ptr <Terrain> clone() const override {
		return std::make_unique <MountainTerrain>(*this);
	}


	TerrainType terrainName() const override {
		return TerrainType::Mountain;
	}

	bool isPassable(UnitType type, bool isFlying) const override {
		if (isFlying == true) return true;
		else return false;
	}


};