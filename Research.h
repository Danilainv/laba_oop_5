#pragma once

#include <string>

class Research {

protected:

	int cost_wood;
	int cost_metal;
	int cost_magic;

public:

	Research(int w = 0, int me = 0, int ma = 0) : cost_wood(w), cost_metal(me), cost_magic(ma) {}

	virtual ~Research() = default;

	int costWood() const {
		return cost_wood;
	}

	int costMetal() const {
		return cost_metal;
	}

	int costMagic() const {
		return cost_magic;
	}

	virtual std::string researchName() const = 0;

	virtual std::unique_ptr<Research> clone() const = 0;

};