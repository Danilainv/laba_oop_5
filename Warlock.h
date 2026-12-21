#pragma once

#include "Unit.h"
#include "CanHex.h"
#include "EffectHex.h"

class Warlock : public Unit, public CanHex {

    int hex_duration = 2;
    int hex_range = 2;

public:


    Warlock() : Unit(100, 0, 0, 15, 3, DamageType::Lightning, 10, 4) {}

    ~Warlock() override = default;

    std::unique_ptr<Unit> clone() const override {
        return std::make_unique<Warlock>(*this);
    }
    std::string typeName() const override {
        return "Warlock";
    }

    UnitType unitType() const override {
        return UnitType::Light;
    }

    void hex(Unit& enemy) override {
        if (logger_) {
            std::ostringstream os;
            os << *this << "hex " << enemy;
            logger_->log({ LogEvent::getCurrentTime(), "INFO", "COMBAT", os.str() });
        }
        enemy.addEffect(std::make_unique<HexEffect>(hex_duration));
    }

    int hexRange() const override {
        return hex_range;
    }

    int hexDuration() const override {
        return hex_duration;
    }


};