#pragma once

class Evasion {

	int base_evasion;



public:

	Evasion(int base = 0)
		: base_evasion(base){
		if (this->base_evasion < 0) this->base_evasion = 0;
	}

	void setEvasion(int ev) {
		if (ev < 0) ev = 0;
		base_evasion = ev;
	}

	int baseEvasion() const {
		return base_evasion;
	}

};