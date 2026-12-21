#pragma once

#include <memory>
#include "NeutralObjects.h"
#include "NeutralObjectsOperators.h"
#include "enumDamageType.h"
#include "DamageBoostStrategy.h"
#include "DefenseBoostStrategy.h"
#include "InteractionStrategy.h"
#include "Unit.h"


class AltarOfPower : public NeutralObjects {

	int buff_duration;
	int buff_bonus;
	std::vector<std::unique_ptr<InteractionStrategy>> strategies_;
	

public:

	AltarOfPower(int x = 0, int y = 0,  int count = 5, int duration = 3, int bonus = 2) : NeutralObjects(x, y, count),
		buff_duration(duration), buff_bonus(bonus) {
		strategies_.push_back(std::make_unique<DefenseBoostStrategy>(duration, bonus));
		strategies_.push_back(std::make_unique<DamageBoostStrategy>(duration, bonus));
	}

	virtual ~AltarOfPower() = default;

	std::string typeName() const override { return "AltarOfPower"; }

	std::map<std::string, int> params() const override {
		return { { "buff_duration", buff_duration } , { "buff_bonus", buff_bonus } };
	}

	void interact(Unit& unit) override {
		if (count_ <= 0) return;
		for (auto& s : strategies_) {
			if (s->canApply(unit)) {
				if (logger_) {
					std::ostringstream os;
					os << unit << "got buff by Altar of power";
					logger_->log({ LogEvent::getCurrentTime(), "INFO", "ENV", os.str() });
				}
				s->apply(unit);
			}
		}
		count_--;
	}

	TrigerType trigerType() const override {
		return TrigerType::onCommand;
	}

	void applyTo(Unit& unit) override {
		unit * *this;
	}

	std::unique_ptr<NeutralObjects> clone() const override {
		return std::make_unique<AltarOfPower>(*this);
	}

	AltarOfPower(const AltarOfPower& other)
		: NeutralObjects(other), buff_duration(other.buff_duration), buff_bonus(other.buff_bonus) {
		for (const auto& s : other.strategies_) {
			strategies_.push_back(s->clone());
		}
	}



}; 
