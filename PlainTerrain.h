#pragma once
#include "Terrain.h"

class PlainTerrain : public Terrain {

public:

	std::unique_ptr <Terrain> clone() const override {
		return std::make_unique <PlainTerrain>(*this);
	}

	TerrainType terrainName() const override {
		return TerrainType::Plain;
	}

};