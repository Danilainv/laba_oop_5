#pragma once
#include "Terrain.h"
#include "EffectWet.h"

class SwampTerrain : public Terrain {

public:

	std::unique_ptr <Terrain> clone() const override {
		return std::make_unique <SwampTerrain>(*this);
	}

	TerrainType terrainName() const override {
		return TerrainType::Swamp;
	}

	std::vector<std::unique_ptr<StatusEffect>> createTileEffect(UnitType type, bool isFlying) const override {
		if (isFlying) return {};
		std::vector<std::unique_ptr<StatusEffect>> e;
		e.push_back(std::make_unique<WetEffect>(2));
		return e;
	}

	float getMovementCostMultiplier(UnitType type, bool isFlying) const override {
		return 2.0;
	}

};