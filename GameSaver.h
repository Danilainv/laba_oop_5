#pragma once

#include "GameMemento.h"
#include "GameField.h"
#include "Unit.h"
#include "Base.h"
#include "NeutralObjects.h"
#include "Ilogger.h"
#include "Serialization.h"

#include <fstream>

class GameSaver {

private:
    GameField& field_;
    std::shared_ptr<ILogger> logger_;

    UnitData takeUnitData(Unit& u) {
        UnitData d;
        d.type = u.typeName();
        d.id = u.id();
        d.hp = u.getHealth().curHp();
        d.maxhp = u.getHealth().maxHp();
        d.armorhp = u.getArmor().armorHp();
        d.armoreff = u.getArmor().armorEffect();
        d.damage = u.getAttack().damage();
        d.range = u.getAttack().attackRange();
        d.dmgtype = int(u.getAttack().damageType());
        d.evasion = u.getEvasion().baseEvasion();
        d.msCur = u.getMoveSpeed().curMs();
        d.msMax = u.getMoveSpeed().maxMs();
        d.x = u.x();
        d.y = u.y();
        d.effects = u.effectsOnUnit();
        return d;
    }

    BaseData takeBaseData(Base& b) {
        BaseData d;
        d.curHp = b.health();
        d.maxHp = b.maxHealth();
        d.armorEff = b.defenseLevel();
        d.max_units = b.maxUnits();
        d.wood = b.wood();
        d.metal = b.metal();
        d.magic = b.magic();
        d.x = b.x();
        d.y = b.y();
        d.researched = b.reser();
        d.unitsIds = b.unitsIds();
        return d;
    }

    MapData takeMapData(GameField& f) {
        MapData d;
        d.width = f.getWidth();
        d.height = f.getHeight();
        d.max_units = f.maxUnits();
        d.TerrainType.resize(d.height, std::vector<int>(d.width));
        for (int y = 0; y < d.height; ++y)
            for (int x = 0; x < d.width; ++x)
                d.TerrainType[y][x] = int(f.getTerrain(x, y)->terrainName());
        return d;
    }

    NeutralObjectsData takeObjectData(NeutralObjects& n) {
        NeutralObjectsData d;
        d.type = n.typeName();
        d.x = n.x();
        d.y = n.y();
        d.count = n.count();
        d.params = n.params();
        return d;
    }

    BuildingData takeBuildingData(Building& b) {
        BuildingData d;
        d.type = b.buildingName();
        d.x = b.x();
        d.y = b.y();
        return d;
    }

    GameProgressData takeProgressData(GameField& f) {
        GameProgressData d;
        d.unitIdCount = f.unitIdCount();
        return d;
    }


public:

    GameSaver(GameField& field, std::shared_ptr<ILogger> logger)
        : field_(field), logger_(logger) {
    }

    GameMemento buildMemento() {
        GameMemento m;
        for (Unit& u : field_) {
            m.units.push_back(takeUnitData(u));
        }
        if (!field_.getBases().empty()) {
            m.bases.push_back(takeBaseData(*field_.getBases().front()));
        }
        m.map = takeMapData(field_);
        for (const auto& o : field_.getNeutralObjects()) {
            m.objects.push_back(takeObjectData(*o));
        }
        for (const auto& b : field_.getBuildings()) {
            m.buildings.push_back(takeBuildingData(*b));
        }
        m.progress = takeProgressData(field_);
        return m;
    }

    bool save(const std::string& filename, std::string& err) {

        GameMemento m = buildMemento();

        std::string body = serializeMemento(m);  
        m.checksum = crc32(body);

        std::ofstream out(filename, std::ios::binary | std::ios::trunc); // RAII
        if (!out.is_open()) { err = "cannot open file for write"; return false; }

        out << "GAME_SAVE_V1\n" << m.version << "\n"
            << std::hex << m.checksum << std::dec << "\n" << body;

        if (!out.good()) { err = "write failed"; return false; }
        return true;

    }

};