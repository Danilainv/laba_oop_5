#pragma once
#include "StatusEffects.h"
#include "enumUnitType.h"

class BuffDefenseBA : public StatusEffect {

	int buff_bonus;

public:

	BuffDefenseBA(int duration, int bonus) : StatusEffect(duration), buff_bonus(bonus) {}

	EffectType getType() const override {
		return EffectType::BuffDefenseBA;
	}

	std::string getStatusName() const override {
		return "BuffDefenseBA";
	}

	int extra() const override {
		return buff_bonus;
	}

	int modifyIncomingDamage(int damage, DamageType type) const override {
		return (damage - buff_bonus > 0)? damage - buff_bonus : 0;
	}

	std::unique_ptr<StatusEffect> clone() const override {
		return std::make_unique<BuffDefenseBA>(*this);
	}

};
