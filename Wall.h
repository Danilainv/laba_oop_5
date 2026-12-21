#pragma once

#include "enumBuildingType.h"
#include <memory>
#include "Building.h"

class Wall : public Building {


public:

	Wall(int x = 0, int y = 0) : Building(x, y) {}

	BuildingType buildingType() override {
		return BuildingType::wall;
	}

	std::string buildingName() override {
		return "wall";
	}

	std::unique_ptr<Building> clone() const override {
		return std::make_unique<Wall>(*this);
	}

};