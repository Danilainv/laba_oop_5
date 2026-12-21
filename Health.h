#pragma once

class Health {

	int max_hp_;
	int cur_hp_;

	public:

		Health(int max_hp_ = 0)
			: max_hp_(max_hp_), cur_hp_(max_hp_) {
			if (this->max_hp_ < 0)   this->max_hp_ = 0;
			if (this->cur_hp_ < 0)   this->cur_hp_ = 0;
		}


		void decrease(int taken_damage) {
			if (taken_damage <= 0) return;

			cur_hp_ -= taken_damage;
			if (cur_hp_ < 0) cur_hp_ = 0;

		}

		void increase(int taken_heal) {
			if (taken_heal <= 0 || isZero()) return;

			cur_hp_ += taken_heal;

			if (cur_hp_ > max_hp_) cur_hp_ = max_hp_;
		}

		bool isZero() const {
			return cur_hp_ == 0;
		}

		int curHp() const {
			return cur_hp_;
		}

		int maxHp() const{
			return max_hp_;
		}

		void setHp(int hp) {
			if (hp < 0) return;
			cur_hp_ = hp;
		}

		void setMaxHp(int hp) {
			if (hp < 0) return;
			max_hp_ = hp;
		}

};