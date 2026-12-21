#pragma once

#include "GameField.h"
#include "Base.h"
#include <iostream>
#include <sstream>
#include <utility>
#include <memory>

#include "ResearchBarrack.h"

#include "KnightCreator.h"
#include "LightArcherCreator.h"
#include "ValkyrieCreator.h"
#include "PriestCreator.h"
#include "WarlockCreator.h"
#include "FireMageCreator.h"
#include "SpearmanCreator.h"
#include "HeavyArcherCreator.h"

#include "GoldChest.h"
#include "Trap.h"
#include "AltarOfPower.h"
#include "EnergySource.h"

#include "Barrack.h"
#include "Wall.h"

#include "Command.h"

#include "ILogger.h"
#include "LogEvent.h"

#include "GameMemento.h"
#include <map>

class CreateUnitMediator {

private:

    GameField& field_;
    std::shared_ptr<ILogger> logger_;

    Base* getBase() const {
        return field_.getBases().empty() ? nullptr : field_.getBases().front().get();
    }

    std::unique_ptr<UnitCreator> makeCreator(const std::string& type) const {
        if (type == "Knight")      return std::make_unique<KnightCreator>();
        if (type == "LightArcher") return std::make_unique<LightArcherCreator>();
        if (type == "Valkyrie")    return std::make_unique<ValkyrieCreator>();
        if (type == "Priest")      return std::make_unique<PriestCreator>();
        if (type == "Warlock")     return std::make_unique<WarlockCreator>();
        if (type == "FireMage")    return std::make_unique<FireMageCreator>();
        if (type == "Spearman")    return std::make_unique<SpearmanCreator>();
        if (type == "HeavyArcher") return std::make_unique<HeavyArcherCreator>();
        return nullptr;
    }

public:

    CreateUnitMediator(GameField& field, std::shared_ptr<ILogger> logger)
        : field_(field),  logger_(logger) {
    }

    CommandResult createUnit(const std::string& type, int x, int y) {

        Base* base_ = getBase();
        if (!base_) return { false, "Create failed: no base.\n" };

        auto creator = makeCreator(type);
        if (!creator) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
                        "Create failed: unknown type" });
            return { false, "Create failed: unknown type.\n" };
        }

        bool check = field_.checkAddUnit(x, y);
        if (!check) { 
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
                        "Create failed: cell is occupeided or out of bounds" });
            return { false, "Create failed: cell is occupeided or out of bounds.\n" };
        }

        auto unit = base_->createUnit(*creator, x, y);
        if (!unit) { 
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
                        "Create failed: base is destroyed or out of unit limit" });
            return { false, "Create failed: base is destroyed or out of unit limit.\n" };
        }

        field_.addUnitOnField(std::move(unit), x, y);

        return { true , ""};

    }
};


class BuildMediator {

private:
    GameField& field_;
    std::shared_ptr<ILogger> logger_;

    Base* getBase() const {
        return field_.getBases().empty() ? nullptr : field_.getBases().front().get();
    }

public:

    BuildMediator(GameField& field, std::shared_ptr<ILogger> logger)
        : field_(field),  logger_(logger) {
    }

    CommandResult build(const std::string& type, int x, int y) {

        Base* base_ = getBase();
        if (!base_) return { false, "Create failed: no base.\n" };

        if (!field_.inBounds(x, y)) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Build failed: coordinates out of bounds" });
            return { false, "Build failed: coordinates out of bounds.\n" };
        }
        if (!field_.isCellFree(x, y)) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Build failed: cell is occupied" });
            return { false, "Build failed: cell is occupied.\n" };
        }

        auto building = base_->build(type, x, y);
        if (!building) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Build failed: unknown type or not enough resources or research" });
            return { false, "Build failed: unknown type or not enough resources or research.\n" };
        }


        if (!field_.addBuilding(std::move(building))) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Build failed: could not place building on field" });

            return { false, "Build failed: could not place building on field.\n" };
        }

        return { true, ""};
    }
};

class ResearchMediator {

private:

    GameField& field_;
    std::vector <std::unique_ptr<Research>> research_for_research;
    std::shared_ptr<ILogger> logger_;

    Base* getBase() const {
        return field_.getBases().empty() ? nullptr : field_.getBases().front().get();
    }

public:

    ResearchMediator(GameField& field, std::shared_ptr<ILogger> logger)
        :  field_(field), logger_(logger) {
        research_for_research.push_back(std::make_unique<ResearchBarrack>(30, 30, 0));
    }

    CommandResult research(const std::string& type) {

        Base* base_ = getBase();
        if (!base_) return { false, "Create failed: no base.\n" };

        Research* res = nullptr;;
        for (auto& r : research_for_research) {
            if (r->researchName() == type) {
                res = r.get();
                break;
            }
        }

        if (!res) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Research failed: unknown research type" });

            return { false, "Research failed: unknown research type.\n" };
        }

        if (base_->researched(type)) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Research failed: has already been researched" });
            return { false, "Research failed: has already been researched.\n" };
        }

        if (!base_->checkResearchCost(res)) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Research failed: not enough resources" });
            return { false, "Research failed: not enough resources.\n" };
        }

        base_->addResearch(res->clone());

        return { true,"" };
    }
};


class MoveUnitMediator {

private:
    GameField& field_;
    std::shared_ptr<ILogger> logger_;

public:

    MoveUnitMediator(GameField& field, std::shared_ptr<ILogger> logger)
        : field_(field), logger_(logger) {
    }

    CommandResult moveUnit(int id, int x, int y) {

        Unit* u = field_.findById(id);

        if (!u || !u->isAlive()) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Move failed: not exists alive unit with this id" });
            return { false, "Move failed: not exists alive unit with this id.\n" };
        }

        if (!field_.inBounds(x, y)) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Move failed: end cell out of bounds" });
            return { false, "Move failed: end cell out of bounds.\n" };
        }

        if (!field_.isCellFree(x, y)) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Move failed: end cell is occupated" });
            return { false, "Move failed: end cell is occupated.\n" };
        }

        int dist = field_.range(u->x(), u->y(), x, y);
        if (dist != 1) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Move failed: distantion isn't equal 1" });
            return { false, "Move failed: distantion isn't equal 1.\n" };
        }

        const auto ter = field_.getTerrain(x, y);
        if (!ter) { 
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Research failed: not enough resources" });
            return { false, "Move failed\n" }; }

        int move_cost = ter->tryEnter(u->unitType(), u->isFlying());
        if (move_cost == 0) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Move failed: this unit can't move on this cell" });
            return { false, "Move failed: this unit can't move on this cell.\n" };
        }

        if (move_cost > u->getMoveSpeed().curMs()) { 
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Move failed: not enough movespeed" });
            return { false, "Move failed: not enough movespeed.\n" }; }
        u->wasteMovement(move_cost);

        field_.moveUnit(u->x(), u->y(), x, y);

        return { true, "" };

    }
};


class AttackUnitMediator {

private:
    GameField& field_;
    std::shared_ptr<ILogger> logger_;
public:

    AttackUnitMediator(GameField& field, std::shared_ptr<ILogger> logger)
        : field_(field), logger_(logger) {
    }

    CommandResult attackUnit(int attacker_id, int target_id) {

        Unit* attacker = field_.findById(attacker_id);

        Unit* target = field_.findById(target_id);

        if (!attacker || !attacker->isAlive()) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
                                   "Attack failed: not exists alive attacker with this id" });
            return { false , "Attack failed: not exists alive attacker with this id.\n" };
        }

        if (!target || !target->isAlive()) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
                       "Attack failed: not exists alive target with this id" });
            return {false, "Attack failed: not exists alive target with this id.\n"};
        }

        if (attacker->haveProhibitions()) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
                       "Attack failed: attacker have prohibitions" });
            return { false, "Attack failed: attacker have prohibitions.\n" };
        }

        int dist = field_.range(attacker->x(), attacker->y(), target->x(), target->y());
        if (dist > attacker->getAttack().attackRange()) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
                       "Attack failed: target out of attacker attack range" });
            return { false, "Attack failed: target out of attacker attack range.\n" };
        }
        if (field_.generateRandomNumber1_100() <= target->getEvasion().baseEvasion() + field_.getTerrain(target->x(), target->y())->getEvasionBonus(dist)) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
                       "Attack missed" });
            return { false, "Attack missed.\n" };
        }

        field_.attackUnit(*attacker, *target);

        return { true, "" };
    }

};


class HealUnitMediator {

private:
    GameField& field_;
    std::shared_ptr<ILogger> logger_;

public:

    HealUnitMediator(GameField& field, std::shared_ptr<ILogger> logger)
        : field_(field), logger_(logger) {
    }

    CommandResult healUnit(int healer_id, int target_id) {

        Unit* healer = field_.findById(healer_id);

        Unit* target = field_.findById(target_id);

        if (!healer || !healer->isAlive()) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Heal failed: not exists alive healer with this id" });
            return { false, "Heal failed: not exists alive healer with this id.\n" };
        }

        if (!target || !target->isAlive()) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Heal failed: not exists alive target with this id" });
            return { false, "Heal failed: not exists alive target with this id.\n" };
        }

        if (healer->haveProhibitions()) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Heal failed: healer have prohibitions" });
            return { false, "Heal failed: healer have prohibitions.\n" };
        }

        auto* healer_ = dynamic_cast<CanHeal*>(healer);
        if (!healer_) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Heal failed: unit can't heal" });
            return { false, "Heal failed: unit can't heal.\n" };
        }

        if (field_.range(healer->x(), healer->y(), target->x(), target->y()) > healer_->healRange()){
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Heal failed: target out of heal range" });
            return { false, "Heal failed: target out of heal range.\n" };
        }

        field_.healUnitAt(healer->x(), healer->y(), target->x(), target->y());

        return {true, ""};
    }

};


class HexUnitMediator {

private:
    GameField& field_;
    std::shared_ptr<ILogger> logger_;

public:

    HexUnitMediator(GameField& field, std::shared_ptr<ILogger> logger)
        : field_(field), logger_(logger) {
    }

    CommandResult hexUnit(int hexer_id, int target_id) {

        Unit* hexer = field_.findById(hexer_id);

        Unit* target = field_.findById(target_id);

        if (!hexer || !hexer->isAlive()) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Hex failed: not exists alive hexer with this id" });
            return {false, "Hex failed: not exists alive hexer with this id.\n"};
        }

        if (!target || !target->isAlive()) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Hex failed: not exists alive target with this id" });
            return { false, "Hex failed: not exists alive target with this id.\n" };
        }

        if (hexer->haveProhibitions()) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Hex failed: hexer have prohibitions" });
            return { false, "Hex failed: hexer have prohibitions.\n" };
        }

        auto* hexer_ = dynamic_cast<CanHex*>(hexer);
        if (!hexer_) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Hex failed: unit can't hex" });
            return { false, "Hex failed: unit can't hex.\n" };
        }

        if (field_.range(hexer->x(), hexer->y(), target->x(), target->y()) > hexer_->hexRange()) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Hex failed: target out of hex range" });
            return { false, "Hex failed: target out of hex range.\n" };
        }

        field_.hexUnitAt(hexer->x(), hexer->y(), target->x(), target->y());

        return { true, "" };

    }

};


class InteractWithObjectMediator {

private:
    GameField& field_;
    std::shared_ptr<ILogger> logger_;

public:

    InteractWithObjectMediator(GameField& field, std::shared_ptr<ILogger> logger)
        : field_(field), logger_(logger) {
    }

    CommandResult interactWithObject(int id) {

        Unit* u = field_.findById(id);

        if (!u || !u->isAlive())  {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Interact failed: not exists alive unit with this id" });
            return { false, "Interact failed: not exists alive unit with this id.\n" };
        }

        NeutralObjects* obj = field_.neutralObjectAt(u->x(), u->y());
        if (!obj || obj->trigerType() != TrigerType::onCommand) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
            "Interact failed: not exists neutral object on unit's cell" });
            return { false, "Interact failed: not exists neutral object on unit's cell.\n"};
        }

        field_.interactWithObjectAt(u->x(), u->y());

        return {true, ""};
    }

};

class UnitInfoMediator {

private:
    GameField& field_;
    std::shared_ptr<ILogger> logger_;

public:

    UnitInfoMediator(GameField& field, std::shared_ptr<ILogger> logger)
        : field_(field), logger_(logger) {
    }

    CommandResult unitInfo(int id) const {
        const Unit* u = field_.findById(id);
        if (!u) {
            if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "USER",
             "unit " + std::to_string(id) + " not found" });
            return { false, "unit " + std::to_string(id) + " not found" };
        }

        std::ostringstream os;
        os << "Unit #" << id << " " << u->typeName()
            << " at (" << u->x() << "," << u->y() << ")"
            << " HP=" << u->getHealth().curHp() << "/" << u->getHealth().maxHp()
            << " armor=" << u->getArmor().armorHp()
            << " evasion=" << u->getEvasion().baseEvasion()
            << " movespeed=" << u->getMoveSpeed().curMs() << "/" << u->getMoveSpeed().maxMs()
            << " dmg=" << u->getAttack().damage()
            << " atck_range=" << u->getAttack().attackRange();

        auto eff = u->effectsOnUnit();
        if (!eff.empty()) {
            os << " effects: ";
            for (const auto& p : eff) {
                os << p.first << " - " << p.second << " ";
            }
        }

        return { true, os.str() };
    }

};

class BaseInfoMediator {

private:

    GameField& field_;
    std::shared_ptr<ILogger> logger_;

    Base* getBase() const {
        return field_.getBases().empty() ? nullptr : field_.getBases().front().get();
    }

public:

    BaseInfoMediator(GameField& field, std::shared_ptr<ILogger> logger)
        : field_(field), logger_(logger) {
    }

    CommandResult baseInfo() const {

        Base* base_ = getBase();
        if (!base_) return { false, "Create failed: no base.\n" };

        std::ostringstream os;
        os << "Base HP=" << base_->health() << "/" << base_->maxHealth()
            << " alive=" << base_->aliveCount() << "/" << base_->maxUnits()
            << " dead=" << base_->deadCount()
            << " wood=" << base_->wood()
            << " metal=" << base_->metal()
            << " magic=" << base_->magic();
        return {true, os.str() };
    }

};

class FieldViewMediator {

private:
    GameField& field_;
    std::shared_ptr<ILogger> logger_;

    static const char* bgForTerrain(TerrainType t) {
        switch (t) {
        case TerrainType::Plain:    return "\033[102m"; // зелёный — трава
        case TerrainType::Forest:   return "\033[42m"; // тёмный — лес
        case TerrainType::Swamp:    return "\033[44m"; // циан — болото
        case TerrainType::Mountain: return "\033[47m"; // белый/серый — горы
        }
        return "\033[40m";
    }

    static char symbolForObject(const NeutralObjects& obj) {
        if (dynamic_cast<const GoldChest*>(&obj))   return '$';
        if (dynamic_cast<const Trap*>(&obj))        return '^';
        if (dynamic_cast<const AltarOfPower*>(&obj))return 'A';
        if (dynamic_cast<const EnergySource*>(&obj))return 'E';
        return '?';
    }

    static char symbolForBuilding(const Building& b) {
        if (dynamic_cast<const Barrack*>(&b))   return 'b';
        if (dynamic_cast<const Wall*>(&b))        return 'w';
        return '?';
    }

public:

    FieldViewMediator(GameField& field, std::shared_ptr<ILogger> logger)
        : field_(field), logger_(logger) {
    }

    CommandResult fieldView() const {

        std::ostringstream os;
        const int W = field_.getWidth();
        const int H = field_.getHeight();
        const char* RESET = "\033[0m";

        for (int x = 0; x <= W + 1; ++x) os << 'x';
        os << '\n';

        for (int y = 0; y < H; ++y) {
            os << 'x';
            for (int x = 0; x < W; ++x) {
                const Terrain* t = field_.getTerrain(x, y);
                os << (t ? bgForTerrain(t->terrainName()) : "\033[49m");

                char ch = ' ';
                if (const Unit* u = field_.whoInPosition(x, y)) ch = u->typeName()[0];
                else if (const NeutralObjects* o = field_.neutralObjectAt(x, y)) {
                    ch = symbolForObject(*o);
                }
                else if (const Building* b = field_.buildingAt(x, y)) {
                    ch = symbolForBuilding(*b);
                }
                else if (const Base* b = field_.baseAt(x, y)) {
                    ch = 'B';
                }
                os << ch << RESET;
            }
            os << 'x' << '\n';
        }

        for (int x = 0; x <= W + 1; ++x) os << 'x';
        os << '\n';

        return {true, os.str() };

    }

};
