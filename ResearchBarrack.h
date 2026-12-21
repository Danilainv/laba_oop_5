#pragma once

#include "Research.h"

class ResearchBarrack : public Research {

public:

	ResearchBarrack(int w = 0, int me = 0, int ma = 0) : Research(w, me ,ma) {}

	std::string researchName() const override {
		return "researchBarrack";
	}

	std::unique_ptr<Research> clone() const override {
		return std::make_unique<ResearchBarrack>(*this);
	}

};