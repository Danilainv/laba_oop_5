#pragma once
#include "StatusEffects.h"


class PoisonEffect : public StatusEffect {

public:

	PoisonEffect(int duration) : StatusEffect(duration) {}

	EffectType getType() const override {
		return EffectType::Poison;
	}

	std::string getStatusName() const override {
		return "Poison";
	}

	int modifyIncomingHeal(int heal) const override {
		if (duration_ <= 0) return heal;
		return heal / 2;
	}

	std::unique_ptr<StatusEffect> clone() const override {
		return std::make_unique<PoisonEffect>(*this);
	}

};
