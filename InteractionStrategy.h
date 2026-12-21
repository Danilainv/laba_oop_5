#pragma once

class Unit;

class InteractionStrategy {

public:

	virtual ~InteractionStrategy() = default;

	virtual bool canApply(Unit& unit) = 0;

	virtual void apply(Unit& unit) = 0;

	virtual std::string strategyName() = 0;

	virtual std::unique_ptr<InteractionStrategy> clone() const = 0;

};