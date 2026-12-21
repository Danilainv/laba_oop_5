#pragma once
#include "InteractionStrategy.h"
#include "BuffDefenseBA.h"
#include "Unit.h"


class DefenseBoostStrategy : public InteractionStrategy {

	int duration_;
	int bonus_;

public:

	DefenseBoostStrategy(int d = 3, int b = 2) : duration_(d), bonus_(b) {}

	virtual ~DefenseBoostStrategy() = default;

	virtual std::string strategyName() override {
		return "DefenseBoost";
	}

	bool canApply(Unit& unit) override {
		if (unit.unitType() == UnitType::Heavy) return true;
		return false;
	}

	void apply(Unit& unit) override {
		unit.addEffect(std::make_unique<BuffDefenseBA>(duration_, bonus_));
	}

	std::unique_ptr<InteractionStrategy> clone() const override {
		return std::make_unique<DefenseBoostStrategy>(*this);
	}


};