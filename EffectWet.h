#pragma once
#include "StatusEffects.h"



class WetEffect : public StatusEffect {

public:

	WetEffect(int duration) : StatusEffect(duration) {}

	EffectType getType() const override {
		return EffectType::Wet;
	}

	std::string getStatusName() const override {
		return "Wet";
	}

	int modifyIncomingDamage(int damage, DamageType type) const override {
		if (duration_ <= 0) return damage;
		if (type == DamageType::Lightning) return (damage * 2);
		if (type == DamageType::Fire) {
			dispell();
			return (damage / 2);
		}
		else return damage;
	}

	std::unique_ptr<StatusEffect> clone() const override {
		return std::make_unique<WetEffect>(*this);
	}

};
