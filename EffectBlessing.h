#pragma once
#include "StatusEffects.h"


class BlessingEffect : public StatusEffect {

public:

	BlessingEffect(int duration) : StatusEffect(duration) {}

	EffectType getType() const override {
		return EffectType::Blessing;
	}

	std::string getStatusName() const override {
		return "Blessing";
	}

	int modifyIncomingDamage(int damage, DamageType type) const override {
		if (duration_ <= 0) return damage;
		if (type == DamageType::Physical) return (damage * 4 / 5);
		else return damage;
	}

	std::unique_ptr<StatusEffect> clone() const override {
		return std::make_unique<BlessingEffect>(*this);
	}

};
