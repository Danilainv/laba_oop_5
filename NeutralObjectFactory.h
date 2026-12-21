#pragma once
#include "GoldChest.h"
#include "Trap.h"
#include "AltarOfPower.h"
#include "EnergySource.h"
#include "GameMemento.h"

class ObjectFactory {

public:

	std::unique_ptr<NeutralObjects> createObjectByData(const NeutralObjectsData& d) {
		if (d.type == "GoldChest") {
			return std::make_unique<GoldChest>(d.x, d.y, d.count,
				d.params.at("wood_amount"), d.params.at("metal_amount"), d.params.at("magic_amount"));
		}
		if (d.type == "Trap") {
			return std::make_unique<Trap>(d.x, d.y, d.params.at("trap_damage") ,d.count
				, static_cast<DamageType>(d.params.at("trap_type")));
		}
		if (d.type == "AltarOfPower") {
			return std::make_unique<AltarOfPower>(d.x, d.y, d.count, 
				d.params.at("buff_duration"), (d.params.at("buff_bonus")));
		}
		if (d.type == "EnergySource") {
			return std::make_unique<EnergySource>(d.x, d.y, d.count);
		}
		return nullptr;
	}

};