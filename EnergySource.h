#pragma once

#include <memory>
#include "NeutralObjects.h"
#include "NeutralObjectsOperators.h"
#include "Unit.h"



class EnergySource : public NeutralObjects {


public:

	EnergySource(int x = 0, int y = 0, int count = 3) : NeutralObjects(x, y, count) {
	}

	virtual ~EnergySource() = default;

	std::string typeName() const override { return "EnergySource"; }

	void interact(Unit& unit) override {
		if (count_ <= 0) return;
		unit.refreshHp();
		if (logger_) {
			std::ostringstream os;
			os << unit << "recovered to full hp";
			logger_->log({ LogEvent::getCurrentTime(), "INFO", "ENV", os.str() });
		}
		count_--;
	}

	std::map<std::string, int> params() const override {
		return { };
	}

	TrigerType trigerType() const override {
		return TrigerType::onCommand;
	}

	void applyTo(Unit& unit) override {
		unit / *this;
	}

	std::unique_ptr<NeutralObjects> clone() const override {
		return std::make_unique<EnergySource>(*this);
	}

	
};
