#pragma once
#include "StatusEffects.h"


class BleedingEffect : public StatusEffect {

public:

	BleedingEffect(int duration) : StatusEffect(duration) {}

	EffectType getType() const override {
		return EffectType::Bleeding;
	}

	std::string getStatusName() const override {
		return "Bleeding";
	}

	int modifyOutgoingDamage(int damage, DamageType type) const override {
		if (duration_ <= 0) return damage;
		if (type == DamageType::Physical) return damage * 4 / 5;
		else return damage;
	}

	int modifyIncomingHeal(int heal) const override {
		dispell();
		return heal;
	}

	std::unique_ptr<StatusEffect> clone() const override {
		return std::make_unique<BleedingEffect>(*this);
	}

};
