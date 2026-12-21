#pragma once

#include "enumBuildingType.h"
#include <memory>
#include "Building.h"

class Barrack : public Building {

public:

	Barrack(int x = 0, int y = 0) : Building(x, y) {}

	BuildingType buildingType() override {
		return BuildingType::barrack;
	}

	std::string buildingName() override {
		return "barrack";
	}

	std::unique_ptr<Building> clone() const override {
		return std::make_unique<Barrack>(*this);
	}

};