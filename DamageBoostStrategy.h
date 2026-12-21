#pragma once
#include "InteractionStrategy.h"
#include "BuffDamageBA.h"
#include "Unit.h"


class DamageBoostStrategy : public InteractionStrategy{

	int duration_;
	int bonus_;

public:

	DamageBoostStrategy(int d = 3, int b = 2) : duration_(d), bonus_(b) {}

	virtual ~DamageBoostStrategy() = default;

	bool canApply(Unit& unit) override {
		if (unit.unitType() == UnitType::Light) return true;
		return false;
	}

	virtual std::string strategyName() override {
		return "DamageBoost";
	}

	void apply(Unit& unit) override {
		unit.addEffect(std::make_unique<BuffDamageBA>(duration_, bonus_));
	}

	std::unique_ptr<InteractionStrategy> clone() const override {
		return std::make_unique<DamageBoostStrategy>(*this);
	}


};