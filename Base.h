#pragma once
#include "Health.h"
#include "Armor.h"
#include "Unit.h"
#include "Building.h"
#include "Research.h"
#include "UnitCreator.h"
#include "UnitObserver.h"

#include <vector>
#include <string>
#include <memory>
#include <algorithm>



class Resources {

private :

	int wood_;
	int metal_;
	int magic_;

public :

	Resources(int wood = 0, int metal = 0, int magic = 0) : wood_(wood), metal_(metal), magic_(magic) {};

	int wood() const { return wood_; }
	int metal() const { return metal_; }
	int magic() const { return magic_; }

	void addWood(int kolvo) { wood_ += kolvo; }
	void addMetal(int kolvo) { metal_ += kolvo; }
	void addMagic(int kolvo) { magic_ += kolvo; }

	bool spendWood(int kolvo) { if (kolvo > wood_) return false; else wood_ -= kolvo; return true; }
	bool spendMetal(int kolvo) { if (kolvo > metal_) return false; else metal_ -= kolvo; return true; }
	bool spendMagic(int kolvo) { if (kolvo > magic_) return false; else magic_ -= kolvo; return true; }
};


class Base : public UnitObserver {

private:

	Health base_hp;
	int base_armor_eff;
	Resources base_resources;
	int max_units;

	int pos_x;
	int pos_y;

	std::vector<Unit*> alive_units;
	std::vector<std::unique_ptr<Unit>> dead_units;

	std::vector <std::unique_ptr<Research>> researched_;

	std::shared_ptr<ILogger> logger_;

	void swap(Base& other) noexcept;

public:

	Base(int maxHp, int armorEffect, int maxUnits, int wood, int metal, int magic);

	Base(const Base& other);     

	Base(Base&& other) noexcept;       

	Base& operator=(const Base& other);

	Base& operator=(Base&& other) noexcept;

	~Base() = default;

	void setLogger(std::shared_ptr<ILogger> logger) { logger_ = logger; }

	int x() const;

	int y() const;

	int health() const;         

	int maxHealth() const;

	int maxUnits() const;

	int defenseLevel() const;

	int wood() const; int metal() const; int magic() const;

	int aliveCount() const;   

	int deadCount() const;

	bool isDestroyed() const;

	void setPosition(int x, int y);

	void setCurHp(int hp) {
		if (hp < 0) hp = 0;
		base_hp.setHp(hp);
	}

	std::unique_ptr<Unit> createUnit(const UnitCreator& creator, int x, int y);

	std::unique_ptr<Building> build(const std::string& type, int x, int y);

	bool checkResearchCost(Research* res) {
		int cost_wood = res->costWood();
		int cost_metal = res->costMetal();
		int cost_magic = res->costMagic();
		if (cost_wood > wood() || cost_metal > metal() || cost_magic > magic()) return false;
		return true;
	}

	void addResearch(std::unique_ptr<Research> res) {
		spendWood(res->costWood());
		spendMetal(res->costMetal());
		spendMagic(res->costMagic());
		if (logger_) {
			std::ostringstream os;
			os << *this << ": research '" + res->researchName() + "' completed";
			logger_->log({ LogEvent::getCurrentTime(), "INFO", "BASE", os.str()});
		}
		researched_.push_back(std::move(res));
	}

	bool researched(const std::string& name) const {
		for (auto& res : researched_) {
			if (name == res->researchName()) return true;
		}
		return false;
	}

	void restoreResearched(const std::vector<std::string>& names);

	//void failCreate(Unit* u);

	void takeDamage(int taken_damage, DamageType type);

	void onUnitDestroyed(Unit& u) override;

	void addWood(int kolvo) {
		base_resources.addWood(kolvo);
	}

	void addMetal(int kolvo) {
		base_resources.addMetal(kolvo);
	}

	void addMagic(int kolvo) {
		base_resources.addMagic(kolvo);
	}

	bool spendWood(int kolvo) {
		return base_resources.spendWood(kolvo);
	}

	bool spendMetal(int kolvo) {
		return base_resources.spendMetal(kolvo);
	}

	bool spendMagic(int kolvo) {
		return base_resources.spendMagic(kolvo);
	}

	std::unique_ptr<Base> clone() const {
		return std::make_unique<Base>(*this);
	}

	std::vector<int> unitsIds() const {
		std::vector <int> ids;
		for (auto& u : alive_units) {
			ids.push_back(u->id());
		}
		return ids;
	}

	std::vector<std::string> reser() const {
		std::vector<std::string> res;
		for (auto& r : researched_) {
			res.push_back(r->researchName());
		}
		return res;
	}

	void registerUnit(Unit* u) {
		if (!u) return;
		auto it = std::find(alive_units.begin(), alive_units.end(), u);
		if (it != alive_units.end()) return;  
		alive_units.push_back(u);
	}

};