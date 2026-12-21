#pragma once
#include <iostream>
#include "Command.h"
#include "Commands.h"
#include <sstream>
#include <array>
#include <algorithm>

inline std::array <std::string, 8> unit_names = {
"Knight",
"LightArcher",
"Valkyrie",
"Priest",
"Warlock",
"FireMage",
"Spearman",
"HeavyArcher" };

inline std::array <std::string, 2> building_names = {
"Barrack",
"Wall" };

inline std::array <std::string, 1> research_names = {
"Barrack"};

struct checkName {

	bool result;
	std::string mbname;

};

inline int moi_min(int a, int b) {
	return (a > b) ? b : a;
}

inline checkName check(const std::string& type) {
	for (const auto& s : unit_names) {
		if (s == type) return { true, "" };
	}
	for (const auto& s : unit_names) {
		int diff = std::abs(static_cast<int>(s.length()) - static_cast<int>(type.length()));
		if (diff > 2) continue;
		int fail = diff;
		std::size_t n =  moi_min(s.length(), type.length());
		for (std::size_t i = 0; i < n; ++i) if (s[i] != type[i]) ++fail;
		if (fail <= 2) return { false, s };
	}
	return { false, "" };
}

class CommandHehehehendler {

protected:
	std::unique_ptr<CommandHehehehendler> next_;

public:
	void setNext(std::unique_ptr<CommandHehehehendler> next) {
		next_ = std::move(next);
	}
	virtual std::unique_ptr<Command> hendle(const std::string& line) = 0;

};



class CreateUnitHendler : public CommandHehehehendler {

public:
	std::unique_ptr<Command> hendle(const std::string& line) override {
		if (!line.starts_with("create unit")) {
			return next_ ? next_->hendle(line) : nullptr;
		}
		std::istringstream iss(line);
		std::string w1, w2, type, at, coords;
		iss >> w1 >> w2 >> type >> at >> coords;

		if (type.empty()) { 
			std::cerr << "Error: create unit requires type\n"; 
			return nullptr; 
		}

		auto check_name = check(type);
		if (check_name.result == false) {
			std::cerr << "unknown unit type \"" << type << "\"";
			if (!check_name.mbname.empty()) std::cerr << ". Maybe u mean \"" << check_name.mbname << "\" ?";
			std::cerr << "\n";
			return nullptr;
		}

		if (at != "at" || coords.empty()) {
			std::cerr << "Error: expected \"at x,y\"\n";
			return nullptr;
		}

		int x, y;
		if (sscanf_s(coords.c_str(), "%d,%d", &x, &y) != 2) {
			std::cerr << "Error: invalid coordinates \"" << coords << "\"\n";
			return nullptr;
		}

		return std::make_unique<CreateUnitCommand>(type, x, y);
	}
};

class BuildHendler : public CommandHehehehendler {

public:
	std::unique_ptr<Command> hendle(const std::string& line) override {
		if (!line.starts_with("build")) {
			return next_ ? next_->hendle(line) : nullptr;
		}
		std::istringstream iss(line);
		std::string w1, type, at, coords;
		iss >> w1  >> type >> at >> coords;

		if (type.empty()) {
			std::cerr << "Error: build requires type\n";
			return nullptr;
		}

		auto it = std::find(building_names.begin(), building_names.end(), type);
		if (it == building_names.end()) {
			std::cerr << "unknown building type \"" << type << "\"";
			return nullptr;
		}

		if (at != "at" || coords.empty()) {
			std::cerr << "Error: expected \"at x,y\"\n";
			return nullptr;
		}

		int x, y;
		if (sscanf_s(coords.c_str(), "%d,%d", &x, &y) != 2) {
			std::cerr << "Error: invalid coordinates \"" << coords << "\"\n";
			return nullptr;
		}

		return std::make_unique<BuildCommand>(type, x, y);
	}
};

class ResearchHendler : public CommandHehehehendler {

public:
	std::unique_ptr<Command> hendle(const std::string& line) override {
		if (!line.starts_with("research")) {
			return next_ ? next_->hendle(line) : nullptr;
		}
		std::istringstream iss(line);
		std::string w1, name;
		iss >> w1 >> name;

		if (name.empty()) {
			std::cerr << "Error: research requires name\n";
			return nullptr;
		}

		auto it = std::find(research_names.begin(), research_names.end(), name);
		if (it == research_names.end()) {
			std::cerr << "unknown research name \"" << name << "\"";
			return nullptr;
		}

		name = "research" + name;

		return std::make_unique<ResearchCommand>(name);
	}
};


class MoveUnitHendler : public CommandHehehehendler {

public:
	std::unique_ptr<Command> hendle(const std::string& line) override {
		if (!line.starts_with("move unit")) {
			return next_ ? next_->hendle(line) : nullptr;
		}
		std::istringstream iss(line);
		std::string w1, w2, id, to, coords;
		iss >> w1 >> w2 >> id >> to >> coords;

		if (to != "to" || coords.empty()) {
			std::cerr << "Error: expected \"to x,y\"\n";
			return nullptr;
		}

		int u;
		if (sscanf_s((id).c_str(), "%d", &u) != 1) {
			std::cerr << "Error: invalid id\n";
			return nullptr;
		}

		int x, y;
		if (sscanf_s(coords.c_str(), "%d,%d", &x, &y) != 2) {
			std::cerr << "Error: invalid coordinates \"" << coords << "\"\n";
			return nullptr;
		}

		return std::make_unique<MoveUnitCommand>(u, x, y);
	}
};


class AttackHendler : public CommandHehehehendler {

public:
	std::unique_ptr<Command> hendle(const std::string& line) override {
		if (!line.starts_with("attack")) {
			return next_ ? next_->hendle(line) : nullptr;
		}
		std::istringstream iss(line);
		std::string w1, unit, id1, target, id2;
		iss >> w1 >> unit >> id1 >> target >> id2;

		if (unit != "unit" || target != "target") {
			std::cerr << "Error: expected \"unit\" instead of" << ((unit != "unit") ? unit : target) << "\n";
			return nullptr;
		}

		int a, t;
		if (sscanf_s((id1 + " " + id2).c_str(), "%d %d", &a, &t) != 2) {
			std::cerr << "Error: invalid ids\n";
			return nullptr;
		}

		return std::make_unique<AttackCommand>(a, t);
	}
};


class HealHendler : public CommandHehehehendler {

public:
	std::unique_ptr<Command> hendle(const std::string& line) override {
		if (!line.starts_with("heal")) {
			return next_ ? next_->hendle(line) : nullptr;
		}
		std::istringstream iss(line);
		std::string w1, unit, id1, target, id2;
		iss >> w1 >> unit >> id1 >> target >> id2;

		if (unit != "unit" || target != "target") {
			std::cerr << "Error: expected \"unit\" instead of" << ((unit != "unit") ? unit : target) << "\n";
			return nullptr;
		}

		int h, t;
		if (sscanf_s((id1 + " " + id2).c_str(), "%d %d", &h, &t) != 2) {
			std::cerr << "Error: invalid ids\n";
			return nullptr;
		}

		return std::make_unique<HealCommand>(h, t);
	}
};


class HexHendler : public CommandHehehehendler {

public:
	std::unique_ptr<Command> hendle(const std::string& line) override {
		if (!line.starts_with("hex")) {
			return next_ ? next_->hendle(line) : nullptr;
		}
		std::istringstream iss(line);
		std::string w1, unit, id1, target, id2;
		iss >> w1 >> unit >> id1 >> target >> id2;

		if (unit != "unit" || target != "target") {
			std::cerr << "Error: expected \"unit\" instead of" << ((unit != "unit") ? unit : target) << "\n";
			return nullptr;
		}

		int h, t;
		if (sscanf_s((id1 + " " + id2).c_str(), "%d %d", &h, &t) != 2) {
			std::cerr << "Error: invalid ids\n";
			return nullptr;
		}

		return std::make_unique<HexCommand>(h, t);
	}
};


class InteractWithObjectHendler : public CommandHehehehendler {

public:
	std::unique_ptr<Command> hendle(const std::string& line) override {
		if (!line.starts_with("interact with object")) {
			return next_ ? next_->hendle(line) : nullptr;
		}
		std::istringstream iss(line);
		std::string w1, w2, w3, id;
		iss >> w1 >> w2 >> w3 >> id;

		int u;
		if (sscanf_s((id).c_str(), "%d", &u) != 1) {
			std::cerr << "Error: invalid ids\n";
			return nullptr;
		}

		return std::make_unique<InteractWithObjectCommand>(u);
	}
};


class UnitInfoHendler : public CommandHehehehendler {

public:
	std::unique_ptr<Command> hendle(const std::string& line) override {
		if (!line.starts_with("unit info")) {
			return next_ ? next_->hendle(line) : nullptr;
		}
		std::istringstream iss(line);
		std::string w1, w2, id;
		iss >> w1 >> w2 >> id;

		int u;
		if (sscanf_s((id).c_str(), "%d", &u) != 1) {
			std::cerr << "Error: invalid ids\n";
			return nullptr;
		}

		return std::make_unique<UnitInfoCommand>(u);
	}
};

class BaseInfoHendler : public CommandHehehehendler {

public:
	std::unique_ptr<Command> hendle(const std::string& line) override {
		if (!line.starts_with("base info")) {
			return next_ ? next_->hendle(line) : nullptr;
		}
		std::istringstream iss(line);
		std::string w1, w2;
		iss >> w1 >> w2;

		return std::make_unique<BaseInfoCommand>();
	}
};

class FieldViewHendler : public CommandHehehehendler {

public:
	std::unique_ptr<Command> hendle(const std::string& line) override {
		if (!line.starts_with("field view")) {
			return next_ ? next_->hendle(line) : nullptr;
		}
		std::istringstream iss(line);
		std::string w1, w2;
		iss >> w1 >> w2;

		return std::make_unique<FieldViewCommand>();
	}
};

class HelpHendler : public CommandHehehehendler {
public:
	std::unique_ptr<Command> hendle(const std::string& line) override {
		if (line == "help") {
			return std::make_unique<HelpCommand>();
		}
		return next_ ? next_->hendle(line) : nullptr;
	}
};

class SetLoggerHendler : public CommandHehehehendler {
public:
	std::unique_ptr<Command> hendle(const std::string& line) override {
		if (!line.starts_with("set logger")) {
			return next_ ? next_->hendle(line) : nullptr;
		}
		std::istringstream iss(line);
		std::string w1, w2, logger, path;
		iss >> w1 >> w2 >> logger >> path;

		return std::make_unique<SetLoggerCommand>(logger, path);
	}
};

class SetFormatHendler : public CommandHehehehendler {
public:
	std::unique_ptr<Command> hendle(const std::string& line) override {
		if (!line.starts_with("set format")) {
			return next_ ? next_->hendle(line) : nullptr;
		}
		std::istringstream iss(line);
		std::string w1, w2, format;
		iss >> w1 >> w2 >> format;

		return std::make_unique<SetFormatCommand>(format);
	}
};

class UnknownCommandHendler : public CommandHehehehendler {
public:
	std::unique_ptr<Command> hendle(const std::string& line) override {
		return std::make_unique<UnknownCommand>();
	}
};


class SaveGameHendler : public CommandHehehehendler {

public:

	std::unique_ptr<Command> hendle(const std::string& line) override {
		if (!line.starts_with("save game")) {
			return next_ ? next_->hendle(line) : nullptr;
		}

		std::istringstream iss(line);
		std::string w1, w2, fileName;
		iss >> w1 >> w2 >> fileName;

		if (fileName.empty()) {
			std::cerr << "Error: save game requires filename\n";
			return nullptr;
		}

		return std::make_unique<SaveGameCommand>(fileName);
	}

};


class LoadGameHendler : public CommandHehehehendler {

public:

	std::unique_ptr<Command> hendle(const std::string& line) override {
		if (!line.starts_with("load game")) {
			return next_ ? next_->hendle(line) : nullptr;
		}

		std::istringstream iss(line);
		std::string w1, w2, fileName;
		iss >> w1 >> w2 >> fileName;

		if (fileName.empty()) {
			std::cerr << "Error: load game requires filename\n";
			return nullptr;
		}

		return std::make_unique<LoadGameCommand>(fileName);
	}
};