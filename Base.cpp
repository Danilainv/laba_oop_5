#include "Base.h"
#include "UnitCreator.h"
#include "Barrack.h"
#include "Wall.h"
#include "ResearchBarrack.h"



Base::Base(int maxHp, int armorEffect, int maxUnits, int wood, int metal, int magic) :
	base_hp(maxHp),
	base_armor_eff(armorEffect < 0 ? 0 : (armorEffect > 100 ? 100 : armorEffect)),
	max_units(maxUnits > 0 ? maxUnits : 1),
	base_resources(wood, metal, magic) {
	alive_units.reserve(max_units);
}

Base::Base(const Base& other) :
	base_hp(other.base_hp),
	base_armor_eff(other.base_armor_eff),
	max_units(other.max_units),
	base_resources(other.base_resources),
	pos_x(other.pos_x), pos_y(other.pos_y){

	dead_units.reserve(other.dead_units.size());
	for (const auto& other_u : other.dead_units) {
		dead_units.push_back(other_u->clone());
	}
	for (const auto& r : other.researched_) {
		researched_.push_back(r->clone());
	}
}

Base::Base(Base&& other) noexcept :
	base_hp(other.base_hp),
	base_armor_eff(other.base_armor_eff),
	max_units(other.max_units),
	base_resources(other.base_resources),
	alive_units(std::move(other.alive_units)),
	researched_(std::move(other.researched_)),
	dead_units(std::move(other.dead_units)),
	pos_x(other.pos_x), pos_y(other.pos_y) {
	other.base_armor_eff = 0;
	other.max_units = 0;
	other.pos_x = 0;
	other.pos_y = 0;
}

void Base::swap(Base& other) noexcept {
	std::swap(base_hp, other.base_hp);
	std::swap(base_armor_eff, other.base_armor_eff);
	std::swap(max_units, other.max_units);
	std::swap(base_resources, other.base_resources);
	std::swap(pos_x, other.pos_x);
	std::swap(pos_y, other.pos_y);
	alive_units.swap(other.alive_units);
	researched_.swap(other.researched_);
	dead_units.swap(other.dead_units);
}

Base& Base::operator=(const Base& other) {
	if (this != &other) {
		Base tmp(other);
		swap(tmp);
	}
	return *this;
}

Base& Base::operator=(Base&& other) noexcept {
	if (this != &other) {
		base_hp = other.base_hp;
		base_armor_eff = other.base_armor_eff;
		max_units = other.max_units;
		base_resources = other.base_resources;
		alive_units = std::move(other.alive_units);
		dead_units = std::move(other.dead_units);
		researched_ = std::move(other.researched_);
		other.base_armor_eff = 0;
		other.max_units = 0;
		other.pos_x = 0;
		other.pos_y = 0;
	}
	return *this;
}

int Base::x() const {
	return pos_x;
}

int Base::y() const {
	return pos_y;
}

int Base::health() const { return base_hp.curHp(); }

int Base::maxHealth() const { return base_hp.maxHp(); }

int Base::maxUnits() const { return max_units; }

int Base::defenseLevel() const { return base_armor_eff; }

int Base::wood() const { return base_resources.wood(); } 
int Base::metal() const { return  base_resources.metal(); } 
int Base::magic() const { return base_resources.magic(); }

int Base::aliveCount() const { return alive_units.size(); }

int Base::deadCount() const { return dead_units.size(); }

bool Base::isDestroyed() const { return base_hp.curHp()<=0; }

void Base::setPosition(int x, int y){
	pos_x = x;
	pos_y = y;
}

std::unique_ptr<Unit> Base::createUnit(const UnitCreator& creator, int x, int y){
	
	if (isDestroyed()) return nullptr;
	if (alive_units.size() >= std::size_t(max_units)) return nullptr;

	auto unit = creator.createUnit();
	if (!unit) return nullptr;
	unit->setPosition(x, y);
	unit->setOwner(this);
	unit->attachObserver(this);


	unit->setLogger(logger_);
	alive_units.push_back(unit.get());
	return unit;

}

std::unique_ptr<Building> Base::build(const std::string& type, int x, int y) {

	int cost_wood = 0, cost_metal = 0;

	std::unique_ptr<Building> b;

	if (type == "Barrack" and researched("researchBarrack")) { cost_wood = 15; cost_metal = 20; b = std::make_unique<Barrack>(x, y); }
	else if (type == "Wall") { cost_wood = 5; cost_metal = 1; b = std::make_unique<Wall>(x, y); }
	else return nullptr;

	if (wood() < cost_wood || metal() < cost_metal) return nullptr;

	if (logger_) {
		std::ostringstream os;
		os << *this << "built " + type + " at (" + std::to_string(x) + "," + std::to_string(y) + ")";
		logger_->log({ LogEvent::getCurrentTime(), "INFO", "BASE", os.str()});
	}

	spendWood(cost_wood);
	spendMetal(cost_metal);
	return b;
}

void Base::restoreResearched(const std::vector<std::string>& names) {
	for (const auto& n : names) {
		if (n == "researchBarrack")
			researched_.push_back(std::make_unique<ResearchBarrack>(30, 30, 0));
	}
}

//void Base::failCreate(Unit* u) {
//	auto it = std::find(alive_units.begin(), alive_units.end(), u);
//	if (it == alive_units.end()) return;
//	(*it)->detachObserver(this);
//	alive_units.erase(it);
//}

void Base::takeDamage(int taken_damage, DamageType type) {
	if (taken_damage <= 0) return;
	if (type == DamageType::Physical) base_hp.decrease(taken_damage * (100-base_armor_eff)/100);
	else base_hp.decrease(taken_damage * (100 - base_armor_eff) / 100 / 2);
}


void Base::onUnitDestroyed(Unit& u) {

	auto it = std::find(alive_units.begin(), alive_units.end(), &u);
	if (it == alive_units.end()) return;
	dead_units.push_back(u.clone());
	u.detachObserver(this);
	alive_units.erase(it);

}

