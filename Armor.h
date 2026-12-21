#pragma once

class Armor {

	int armor_hp_;
	int armor_effect_;


	int decreaseAhp(int dmg_to_ap) {
		if (dmg_to_ap > armor_hp_) {
			int extra_dmg = dmg_to_ap - armor_hp_;
			armor_hp_ = 0;
			return extra_dmg;
		}
		else {
			armor_hp_ -= dmg_to_ap;
		}
		return 0;
	}


	public:

		Armor(int armor_hp_ = 0, int armor_effect_ = 0) 
			: armor_hp_(armor_hp_), armor_effect_(armor_effect_) {
			if (this->armor_effect_ < 0)   this->armor_effect_ = 0;
			if (this->armor_effect_ > 100) this->armor_effect_ = 100;
			if (this->armor_hp_ < 0)   this->armor_hp_ = 0;

		}

		void setArmorHp(int hp) {
			if (hp < 0) hp = 0;
			armor_hp_ = hp;
		}

		void setArmorEff(int ef) {
			if (ef < 0) ef = 0;
			if (ef > 100) ef = 100;
			armor_effect_ = ef;
		}

		int absorbDamage(int taken_damage) {

			if (taken_damage <= 0) return 0;

			if (!isBroken()) {

				int dmg_to_hp = taken_damage * (100 - armor_effect_) / 100;
				int dmg_to_ap = taken_damage - dmg_to_hp;


				return dmg_to_hp + decreaseAhp(dmg_to_ap);

			}
			else return taken_damage;

		}


		bool isBroken() const {
			return armor_hp_ == 0 ;
		}

		int armorHp() const {
			return armor_hp_;
		}

		int armorEffect() const {
			return armor_effect_;
		}



};