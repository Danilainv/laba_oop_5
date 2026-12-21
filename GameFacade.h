#pragma once
#include <iostream>
#include <sstream>
#include <utility>
#include <memory>

#include "GameField.h"
#include "Base.h"

#include "MainMediator.h"

#include "Command.h"

#include "LoggingProxy.h"

#include "GameSaver.h"
#include "GameLoader.h"

#include "PlainTerrain.h"
#include "ForestTerrain.h"
#include "SwampTerrain.h"
#include "MountainTerrain.h"

#include "UnitCreator.h"
#include "NeutralObjectFactory.h"

inline std::unique_ptr<UnitCreator> makeCreator(const std::string& type) {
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

class CommandHehehehendler;

class GameFacade {

private:

	GameField& field_;

	std::shared_ptr<LoggingProxy> logger_;

	CreateUnitMediator create_mediator_;
	AttackUnitMediator attack_mediator_;
	HealUnitMediator heal_mediator_;
	HexUnitMediator hex_mediator_;
	MoveUnitMediator move_mediator_;
	InteractWithObjectMediator interact_mediator_;
	BuildMediator build_mediator_;
	ResearchMediator research_mediator_;
	UnitInfoMediator unit_info_mediator_;
	BaseInfoMediator base_info_mediator_;
	FieldViewMediator field_view_mediator_;

	std::unique_ptr<CommandHehehehendler> first_handler_;

public:
	
	GameFacade(GameField& field, std::shared_ptr<LoggingProxy> logger) : field_(field), logger_(logger), create_mediator_(field, logger_),
		attack_mediator_(field, logger_), heal_mediator_(field, logger_), hex_mediator_(field, logger_), move_mediator_(field, logger_),
		interact_mediator_(field, logger_), unit_info_mediator_(field, logger_), base_info_mediator_(field, logger_),
		build_mediator_(field, logger_), research_mediator_(field, logger_),
		field_view_mediator_(field, logger_) {

		field_.setLogger(logger_);

		if (!field_.getBases().empty()) {
			field_.getBases().front()->setLogger(logger_);
		}
	};

	~GameFacade();

	CommandResult setLogger(const std::string& type, const std::string& arg) {
		if (!logger_) return { false, "logger unavailable" };
		if (!logger_->setLoggerFromString(type, arg)) {
			return { false, "set logger failed: unknown type or cannot open file\n" };
		}
		logger_->log({ LogEvent::getCurrentTime(), "INFO", "SYSTEM",
					  "logger set to " + type + (arg.empty() ? "" : " " + arg) });
		return { true, "" };
	}

	CommandResult setFormat(const std::string& type) {
		if (!logger_) return { false, "logger unavailable" };
		if (!logger_->setFormatterFromString(type)) {
			return { false, "set format failed: unknown format\n" };
		}
		logger_->log({ LogEvent::getCurrentTime(), "INFO", "SYSTEM",
					  "format set to " + type });
		return { true, "" };
	}

	std::shared_ptr<LoggingProxy> logger() const { return logger_; }

	CommandResult createUnit(const std::string& type, int x, int y) {

		return create_mediator_.createUnit(type, x, y);

	}

	CommandResult build(const std::string& type, int x, int y) {

		return build_mediator_.build(type, x, y);
	}

	CommandResult research(const std::string& type) {

		return research_mediator_.research(type);

	}

	CommandResult moveUnit(int id, int x, int y) {

		return move_mediator_.moveUnit(id, x, y);

	}

	CommandResult attackUnit(int attacker_id, int target_id) {

		return attack_mediator_.attackUnit(attacker_id, target_id);

	}

	CommandResult interactWithObject(int id) {

		return interact_mediator_.interactWithObject(id);

	}

	CommandResult healUnit(int healer_id, int target_id) {
		return heal_mediator_.healUnit(healer_id, target_id);
	}

	CommandResult hexUnit(int hexer_id, int target_id) {
		return hex_mediator_.hexUnit(hexer_id, target_id);
	}

	CommandResult unitInfo(int id) const {
		return unit_info_mediator_.unitInfo(id);
	}

	CommandResult baseInfo() const {
		return base_info_mediator_.baseInfo();
	}

	CommandResult fieldView() const {

		return field_view_mediator_.fieldView();

	}

	CommandResult saveGame(const std::string& filename) {
		GameSaver saver(field_, logger_);
		std::string err;
		if (!saver.save(filename, err)) {
			if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "SAVE", err });
			return { false, "Save failed: " + err + "\n" };
		}
		if (logger_) logger_->log({ LogEvent::getCurrentTime(), "INFO", "SAVE",
								   "Saved to " + filename });
		return { true, "" };
	}
	
	bool restore(const GameMemento& m);

	CommandResult loadGame(const std::string& filename) {
		GameMemento m; std::string err;

		if (!GameLoader::load(filename, m, err)) {
			if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "LOAD", "Load failed: " + err });
			return { false, "Load failed: " + err + "\n" };
		}

		if (!restore(m)) {
			if (logger_) logger_->log({ LogEvent::getCurrentTime(), "WARNING", "LOAD", "Load failed: restore error" });
			return { false, "Load failed: restore error\n" };
		}

		if (logger_) logger_->log({ LogEvent::getCurrentTime(), "INFO", "LOAD", "Loaded from " + filename });
		return { true, "" };
	}

	GameMemento createMemento() const {
		GameSaver saver(field_, logger_);
		return saver.buildMemento();
	}

	void setHandler(std::unique_ptr<CommandHehehehendler> handler);

	CommandResult processInput(const std::string& line);

};