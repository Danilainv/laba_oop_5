#pragma once

#include <string>
#include "enumEffectType.h"
#include "enumDamageType.h"
#include <memory>

class StatusEffect {

protected :

    mutable int duration_;

public:

	StatusEffect(int duration) : duration_(duration) 
	{duration_ = (duration > 0) ? duration : 0; };

	virtual void onTurnedEnd() {
		if (duration_ > 0) duration_--;
	}

	bool isExpired() const { return duration_ <= 0; }

	int duration() const { return duration_; }

	virtual int extra() const { return 0; }

	virtual EffectType getType() const = 0;

	virtual std::string getStatusName() const = 0;

	void dispell() const { duration_ = 0; }

	virtual int modifyIncomingDamage(int damage, DamageType type) const { return damage; }

	virtual int modifyIncomingHeal(int damage) const { return damage; }
	
	virtual int modifyOutgoingDamage(int damage, DamageType type) const { return damage; }

	virtual int modifyCurrentMoveSpeed(int move_speed) const { return move_speed; }

	virtual bool prohibitActions() const { return false; };

	virtual void refreshEffect(const StatusEffect& other) {
		if (other.duration_ > this->duration_) {
			this->duration_ = other.duration_;
		}
	}

	virtual std::unique_ptr<StatusEffect> clone() const = 0;

};