#pragma once
#include <string>

#include "BuffDamageBA.h"
#include "BuffDefenseBA.h"
#include "EffectBleeding.h"
#include "EffectBlessing.h"
#include "EffectHex.h"
#include "EffectPoison.h"
#include "EffectSlow.h"
#include "EffectWet.h"



class StatusFactory {

public:

	std::unique_ptr<StatusEffect> createEffect(const std::string& name, int duration) {
		if (name == "Bleeding") return std::make_unique<BleedingEffect>(duration);
		if (name == "Blessing") return std::make_unique<BlessingEffect>(duration);
		if (name == "Hex") return std::make_unique<HexEffect>(duration);
		if (name == "Poison") return std::make_unique<PoisonEffect>(duration);
		if (name == "Slow") return std::make_unique<SlowEffect>(duration / 1024, duration % 1024);
		if (name == "Wet") return std::make_unique<WetEffect>(duration);
		if (name == "BuffDamageBA") return std::make_unique<BuffDamageBA>(duration / 1024, duration % 1024);
		if (name == "BuffDefenseBA") return std::make_unique<BuffDefenseBA>(duration / 1024, duration % 1024);
		return nullptr;
	}

};