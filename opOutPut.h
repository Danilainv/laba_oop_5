#pragma once
#include <ostream>

class Unit;
class Base;
class NeutralObjects;

std::ostream& operator<<(std::ostream& os, const Unit& u);

std::ostream& operator<<(std::ostream& os, const Base& b);

std::ostream& operator<<(std::ostream& os, const NeutralObjects& o);

