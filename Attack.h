#pragma once
#include "enumDamageType.h"

class Attack {

	int damage_;
	int attack_range_;
	DamageType type_;

	public :

		Attack(int damage = 1, int attack_range = 1, DamageType type = DamageType::Physical)
			:damage_(damage), attack_range_(attack_range), type_(type) {
			if (this->attack_range_ < 1) this->attack_range_ = 1;
			if (this->damage_ < 1) this->damage_ = 1;
		}

		void setDamage(int dmg) {
			if (dmg < 1) dmg = 1;
			damage_ = dmg;
		}

		void setRange(int rng) {
			if (rng < 1) rng = 1;
			attack_range_ = rng;
		}

		void setType(int type) {
			type_ = static_cast<DamageType>(type);
		}

		int damage() const {
			return damage_;
		}

		int attackRange() const {
			return attack_range_;
		}

		DamageType damageType() const {
			return type_;
		}

};