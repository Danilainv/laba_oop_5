#pragma once

class Unit;
class GoldChest;
class Trap;
class AltarOfPower;
class EnergySource;

Unit& operator+(Unit& unit, GoldChest& gold_chest);
Unit& operator-(Unit& unit, Trap& trap);
Unit& operator*(Unit& unit, AltarOfPower& altar);
Unit& operator/(Unit & unit, EnergySource& source);