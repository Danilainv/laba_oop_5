#pragma once

class Unit;

class CanHex {
public:
    virtual ~CanHex() = default;
    virtual void hex(Unit& enemy) = 0;
    virtual int  hexRange() const = 0;
    virtual int  hexDuration() const = 0;
};