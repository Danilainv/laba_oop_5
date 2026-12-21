#pragma once

#include <memory>
#include "enumTrigerType.h"
#include "Ilogger.h"
#include "LogEvent.h"
#include "opOutPut.h"
#include <map>

class Unit;

class NeutralObjects {

protected:

	int pos_x;
	int pos_y;
	int count_;

	std::shared_ptr<ILogger> logger_;

public:

	NeutralObjects(int x = 0, int y = 0, int count = 0) : pos_x(x) , pos_y(y), count_(count) {}

	virtual ~NeutralObjects() = default;

	int x() const { return pos_x; }
	int y() const { return pos_y; }
	int count() const { return count_; }

	virtual std::map<std::string, int> params() const = 0;

	void setPosition(int x, int y) {
		pos_x = x;
		pos_y = y;
	}

	void setLogger(std::shared_ptr<ILogger> logger) { logger_ = logger; }

	virtual TrigerType trigerType() const = 0;

	virtual void interact(Unit& unit) = 0;

	virtual void applyTo(Unit& unit) = 0;

	virtual bool isConsumed() const { 
		if (count_ <= 0) return true;
		return false;
	}
	
	virtual std::unique_ptr<NeutralObjects> clone() const = 0;

	virtual std::string typeName() const = 0;

};