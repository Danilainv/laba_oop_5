#include "GameFacade.h"

#include "CommandHendler.h"   // полный CommandHehehehendler
#include "Commands.h"         // полный Command

GameFacade::~GameFacade() = default;

void GameFacade::setHandler(std::unique_ptr<CommandHehehehendler> handler) {
    first_handler_ = std::move(handler);
}


CommandResult GameFacade::processInput(const std::string& line) {
    if (!first_handler_) {
        return { false, "no handler configured" };
    }

    if (logger_) {
        logger_->log({ LogEvent::getCurrentTime(), "INFO", "USER", line });
    }

    auto cmd = first_handler_->hendle(line);
    if (!cmd) {
        return { false, "" };
    }
    return cmd->execute(*this);
}

bool GameFacade::restore(GameMemento& m) {

	if (m.map.width <= 0 || m.map.height <= 0) return false;
	if ((int)m.map.TerrainType.size() != m.map.height) return false;

	try {

		GameField newField(m.map.width, m.map.height, m.map.max_units);
		newField.setLogger(logger_);


		for (int y = 0; y < m.map.height; y++) {
			for (int x = 0; x < m.map.width; x++) {
				int tt = m.map.TerrainType[y][x];
				std::unique_ptr<Terrain> ter;
				switch (static_cast<TerrainType>(tt)) {
				case TerrainType::Plain:    ter = std::make_unique<PlainTerrain>(); break;
				case TerrainType::Forest:   ter = std::make_unique<ForestTerrain>(); break;
				case TerrainType::Swamp:    ter = std::make_unique<SwampTerrain>(); break;
				case TerrainType::Mountain: ter = std::make_unique<MountainTerrain>(); break;
				default: return false;
				}
				if (!newField.setTerrain(std::move(ter), x, y)) return false;
			}
		}

		Base* newBase = nullptr;
		for (const auto& b : m.bases) {
			auto base = std::make_unique<Base>(b.maxHp, b.armorEff, b.max_units, b.wood, b.metal, b.magic);
			base->setCurHp(b.curHp);
			base->setPosition(b.x, b.y);
			base->setLogger(logger_);
			base->restoreResearched(b.researched);
			Base* ptr = base.get();
			if (!newField.addBase(std::move(base), b.x, b.y)) return false;
			newBase = ptr;
		}


		for (const auto& u : m.units) {
			auto creator = makeCreator(u.type);   // твой маппинг type -> Creator
			if (!creator) return false;                       // неизвестный тип → отмена
			auto unit = creator->createUnit();
			if (!unit) return false;

			// восстановить поля (через restoreState / сеттеры)
			unit->restoreState(u);          // см. ниже
			unit->setLogger(logger_);
			unit->setOwner(newBase);        // если база есть
			if (newBase) {
				unit->attachObserver(newBase);
				newBase->registerUnit(unit.get());
			}
			// addUnitRaw, чтобы не перезаписать id
			newField.addUnitRaw(std::move(unit));
		}

		for (const auto& o : m.objects) {

			ObjectFactory oFact;
			auto obj = oFact.createObjectByData(o);
			if (!obj) return false;
			obj->setLogger(logger_);
			newField.addNeutralObject(std::move(obj));
		}

		for (const auto& b : m.buildings) {
			std::unique_ptr<Building> bld;
			if (b.type == "Barrack") bld = std::make_unique<Barrack>(b.x, b.y);
			else if (b.type == "Wall") bld = std::make_unique<Wall>(b.x, b.y);
			else return false;
			newField.addBuilding(std::move(bld));
		}

		newField.setUnitIdCount(m.progress.unitIdCount);

		field_ = std::move(newField);
	}
	catch (const std::exception&) {
		return false;
	}

	return true;

}