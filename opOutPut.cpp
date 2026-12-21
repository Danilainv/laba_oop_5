#pragma once
#include <ostream>
#include "Base.h"
#include "Unit.h"
#include "NeutralObjects.h"

std::ostream& operator<<(std::ostream& os, const Unit& u) {
    os << "Unit " << u.typeName()
        << " (" << u.id() << ")"
        << " at (" << u.x() << "," << u.y() << ") ";
    return os;
}

std::ostream& operator<<(std::ostream& os, const Base& b) {
    os << "Base at (" << b.x() << "," << b.y() << ") ";
    return os;
}

std::ostream& operator<<(std::ostream& os, const NeutralObjects& o) {
    os << "NeutralObject " << o.typeName()
        << " at (" << o.x() << "," << o.y() << ") ";
    return os;
}

