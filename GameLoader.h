#pragma once
#include <string>
#include "GameMemento.h"
#include "FileValidator.h"
#include "json.hpp"
#include <fstream>
#include <sstream>


class GameLoader {

public:

	inline static bool load(const std::string& filename, GameMemento& out, std::string& err) {
		std::string body;
		if (!FileValidator::validateAndRead(filename, body, err)) return false;


		try {
			nlohmann::json j = nlohmann::json::parse(body);
			GameMemento m;
			m.version = j.at("version").get<int>();
			m.checksum = 0;

			for (const auto& ju : j.at("units")) {
				UnitData u;
				u.type = ju.at("type").get<std::string>();
				u.id = ju.at("id").get<int>();
				u.hp = ju.at("hp").get<int>();
				u.maxhp = ju.at("maxhp").get<int>();
				u.armorhp = ju.at("armorhp").get<int>();
				u.armoreff = ju.at("armoreff").get<int>();
				u.damage = ju.at("damage").get<int>();
				u.range = ju.at("range").get<int>();
				u.dmgtype = ju.at("dmgtype").get<int>();
				u.evasion = ju.at("evasion").get<int>();
				u.msCur = ju.at("msCur").get<int>();
				u.msMax = ju.at("msMax").get<int>();
				u.x = ju.at("x").get<int>();
				u.y = ju.at("y").get<int>();
				for (auto it = ju.at("effects").begin(); it != ju.at("effects").end(); it++) {
					u.effects[it.key()] = it.value().get<int>();
				}
				m.units.push_back(std::move(u));
			}

			for (const auto& jb : j.at("bases")) {
				BaseData b;
				b.curHp = jb.at("curHp").get<int>();
				b.maxHp = jb.at("maxHp").get<int>();
				b.armorEff = jb.at("armorEff").get<int>();
				b.max_units = jb.at("max_units").get<int>();
				b.wood = jb.at("wood").get<int>();
				b.metal = jb.at("metal").get<int>();
				b.magic = jb.at("magic").get<int>();
				b.x = jb.at("x").get<int>();
				b.y = jb.at("y").get<int>();
				for (const auto& s : jb.at("researched")) b.researched.push_back(s.get<std::string>());
				for (const auto& id : jb.at("unitsIds")) b.unitsIds.push_back(id.get<int>());
				m.bases.push_back(std::move(b));
			}

			const auto& jm = j.at("map");
			m.map.width = jm.at("width").get<int>();
			m.map.height = jm.at("height").get<int>();
			m.map.max_units = jm.at("maxUnits").get<int>();
			for (const auto& row : jm.at("terrainTypes")) {
				std::vector<int> r;
				for (const auto& v : row) r.push_back(v.get<int>());
				m.map.TerrainType.push_back(std::move(r));
			}

			for (const auto& jo : j.at("objects")) {
				NeutralObjectsData o;
				o.type = jo.at("type").get<std::string>();
				o.x = jo.at("x").get<int>();
				o.y = jo.at("y").get<int>();
				o.count = jo.at("count").get<int>();
				for (auto it = jo.at("params").begin(); it != jo.at("params").end(); ++it)
					o.params[it.key()] = it.value().get<int>();
				m.objects.push_back(std::move(o));
			}

			for (const auto& jb : j.at("buildings")) {
				BuildingData b;
				b.type = jb.at("type").get<std::string>();
				b.x = jb.at("x").get<int>();
				b.y = jb.at("y").get<int>();
				m.buildings.push_back(std::move(b));
			}


			m.progress.unitIdCount = j.at("progress").at("unitIdCount").get<int>();

			out = std::move(m);

			return true;

		}

		catch (const std::exception& e) {
			err = std::string("json parse error: ") + e.what();
			return false;
		}

	}




};