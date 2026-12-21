#pragma once
#include "StatusEffects.h"


class SlowEffect : public StatusEffect {

	int power_;

public:

	SlowEffect(int duration, int power) : StatusEffect(duration), power_(power) {}

	EffectType getType() const override {
		return EffectType::Slow;
	}

	std::string getStatusName() const override {
		return "Slow";
	}

	int extra() const override {
		return power_;
	}

	int modifyCurrentMoveSpeed(int move_speed) const override {
		if (duration_ <= 0) return move_speed;
		return move_speed * (100 - power_) / 100;
	}

	std::unique_ptr<StatusEffect> clone() const override {
		return std::make_unique<SlowEffect>(*this);
	}

};
