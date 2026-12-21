#pragma once

class Unit;

class UnitObserver {

public:
	virtual ~UnitObserver() = default;
	virtual void onUnitDestroyed(Unit&) = 0;
};