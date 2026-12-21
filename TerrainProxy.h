#pragma once
#include "enumTerrainType.h"
#include "StatusEffects.h"
#include "Terrain.h"
#include <vector>



class TerrainProxy : public Terrain {

	std::unique_ptr<Terrain> real_;

public:

	explicit TerrainProxy(std::unique_ptr<Terrain> real) : real_(std::move(real)) {}

	int tryEnter(UnitType type, bool isFlying) const override {
		if (isFlying) return 1;
		return real_->tryEnter(type, isFlying);
	}

	bool isPassable(UnitType type, bool isFlying) const override {
		if (isFlying) return true;
		return real_->isPassable(type, isFlying);
	}

	int getEvasionBonus(int range) const override {
		return real_->getEvasionBonus(range);
	}

	float getMovementCostMultiplier(UnitType type, bool isFlying) const override {
		if (isFlying) return 1.0;
		return real_->getMovementCostMultiplier(type, isFlying);
	}

	std::vector<std::unique_ptr<StatusEffect>> createTileEffect(UnitType type, bool isFlying) const override {
		if (isFlying) return {};
		return real_->createTileEffect(type, isFlying);
	}

	std::unique_ptr<Terrain> clone() const override {
		return std::make_unique<TerrainProxy>(real_->clone());
	}

	TerrainType terrainName() const override {
		return real_->terrainName();
	}

};