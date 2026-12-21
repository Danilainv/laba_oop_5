#pragma once
#include "StatusEffects.h"
#include "enumUnitType.h"

class BuffDamageBA : public StatusEffect {

	int buff_bonus;

public:

	BuffDamageBA(int duration, int bonus) : StatusEffect(duration), buff_bonus(bonus) {}

	EffectType getType() const override {
		return EffectType::BuffDamageBA;
	}

	std::string getStatusName() const override {
		return "BuffDamageBA";
	}

	int extra() const override {
		return buff_bonus;
	}

	int modifyOutgoingDamage(int damage, DamageType type) const override {
		return damage + buff_bonus;
	}

	std::unique_ptr<StatusEffect> clone() const override {
		return std::make_unique<BuffDamageBA>(*this);
	}

};
