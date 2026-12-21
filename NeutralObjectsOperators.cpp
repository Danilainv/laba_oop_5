#include "NeutralObjectsOperators.h"

#include "Unit.h"
#include "GoldChest.h"
#include "Trap.h"
#include "AltarOfPower.h"
#include "EnergySource.h"

Unit& operator+(Unit& unit, GoldChest& gold_chest) {
	gold_chest.interact(unit);
	return unit;
}

Unit& operator-(Unit& unit, Trap& trap) {
	trap.interact(unit);
	return unit;
}

Unit& operator*(Unit& unit, AltarOfPower& altar) {
	altar.interact(unit);
	return unit;
}

Unit& operator/(Unit& unit, EnergySource& source) {
	source.interact(unit);
	return unit;
}