#pragma once

#include "enumBuildingType.h"
#include <memory>

class Building {

protected:

	int pos_x;
	int pos_y;

public:

	Building(int x = 0, int y = 0) : pos_x(x), pos_y(y) {}

	virtual ~Building() = default;

	int x() const { return pos_x; }
	int y() const { return pos_y; }
	void setPosition(int x, int y) {
		pos_x = x;
		pos_y = y;
	}

	virtual BuildingType buildingType() = 0;

	virtual std::string buildingName() = 0;

	virtual std::unique_ptr<Building> clone() const = 0;

};