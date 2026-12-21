#pragma once

class Unit;

class CanHeal {
public:
    virtual ~CanHeal() = default;
    virtual void heal(Unit& ally) = 0;
    virtual int  healRange() const = 0;
    virtual int  healPower() const = 0;
};