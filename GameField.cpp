
#include "GameField.h"
#include <utility>
#include <random>
#include "PlainTerrain.h"

GameField::GameField(int width, int height, int max):	
	width_field(width > 0 ? width : 1),
	height_field(height > 0 ? height : 1),
	max_units(max > 0 ? max : 1) {
		units_on_field.reserve(max_units);
		terrain_map.resize(height);
		for (auto& row : terrain_map) {
			row.reserve(width);
			for (int x = 0; x < width; ++x)
				row.push_back(std::make_unique<TerrainProxy>(std::make_unique<PlainTerrain>()));
		}
	}


GameField::GameField(const GameField& other) :
	width_field(other.width_field),
	height_field(other.height_field),
	max_units(other.max_units),
	unit_id_count(other.unit_id_count) {
		units_on_field.reserve(other.units_on_field.size());
		for (const auto& other_u : other.units_on_field) {
			units_on_field.push_back(other_u->clone());
		}
		terrain_map.resize(other.height_field);
		for (int y = 0; y < other.height_field; y++) {
			terrain_map[y].resize(other.width_field);

			for (int x = 0; x < other.width_field; x++) {
				terrain_map[y][x] = other.terrain_map[y][x]->clone();
			}
		}
		neutral_objects_.reserve(other.neutral_objects_.size());
		for (const auto& other_n : other.neutral_objects_) {
			neutral_objects_.push_back(other_n->clone());
		}
		building_.reserve(other.building_.size());
		for (const auto& other_b : other.building_) {
			building_.push_back(other_b->clone());
		}
		for (const auto& other_b : other.bases_) {
			bases_.push_back(other_b->clone());
		}

		for (auto& u : units_on_field) {
			Base* new_owner = nullptr;
			for (std::size_t i = 0; i < other.bases_.size(); ++i) {
				if (u->owner() && u->owner()->x() == other.bases_[i]->x()
					&& u->owner()->y() == other.bases_[i]->y()) {
					new_owner = bases_[i].get();
					break;
				}
			}
			if (new_owner) {
				u->setOwner(new_owner);
				u->attachObserver(new_owner);
				new_owner->registerUnit(u.get()); 
			}
		}

	}

GameField::GameField(GameField&& other) noexcept :
	width_field(other.width_field),
	height_field(other.height_field),
	max_units(other.max_units),
	unit_id_count(other.unit_id_count),
	units_on_field(std::move(other.units_on_field)),
	terrain_map(std::move(other.terrain_map)),
	neutral_objects_(std::move(other.neutral_objects_)),
	building_(std::move(other.building_)),
	bases_(std::move(other.bases_)){
	other.width_field = 0;
	other.height_field = 0;
	other.max_units = 0;
}


void GameField::swap(GameField& other) noexcept {
	std::swap(width_field, other.width_field);
	std::swap(height_field, other.height_field);
	std::swap(max_units, other.max_units);
	std::swap(unit_id_count, other.unit_id_count);
	units_on_field.swap(other.units_on_field);
	terrain_map.swap(other.terrain_map);
	neutral_objects_.swap(other.neutral_objects_);
	building_.swap(other.building_);
	bases_.swap(other.bases_);
}

GameField& GameField::operator=(const GameField& other) {
	if (this != &other) {
		GameField tmp(other);
		swap(tmp);
	}
	return *this;
}

GameField& GameField::operator=(GameField&& other) noexcept {
	if (this != &other) {
		width_field = other.width_field;
		height_field = other.height_field;
		max_units = other.max_units;
		unit_id_count = other.unit_id_count;
		units_on_field = std::move(other.units_on_field);
		terrain_map = std::move(other.terrain_map);
		neutral_objects_ = std::move(other.neutral_objects_);
		building_ = std::move(other.building_);
		bases_ = std::move(other.bases_);
		other.width_field = 0;
		other.height_field = 0;
		other.max_units = 0;
	}
	return *this;
}

bool GameField::inBounds(int x, int y) const {
	return (x >= 0) && (x < width_field) && (y >= 0) && (y < height_field);
}

bool GameField::isCellFree(int x, int y) const {
	for (const auto& u : units_on_field) {
		if (u->x() == x && u->y() == y) return false;
	}
	for (const auto& u : bases_) {
		if (u->x() == x && u->y() == y) return false;
	}
	for (const auto& u : building_) {
		if (u->x() == x && u->y() == y) return false;
	}
	return true;
}

bool GameField::checkAddUnit(int x, int y) {

	if (units_on_field.size() >= max_units) return false;
	if (!inBounds(x, y)) return false;
	if (!isCellFree(x, y)) return false;

	return true;

}

std::unique_ptr<Unit> GameField::addUnitOnField(std::unique_ptr<Unit> unit, int x, int y) {

	if (!checkAddUnit(x, y)) return unit;

	unit->setPosition(x, y);
	applyTileEffects(*unit);
	unit->setId(unit_id_count++);

	if (logger_) {
		std::ostringstream os;
		os << *unit->owner() << "created " << *unit;
		logger_->log({ LogEvent::getCurrentTime(), "INFO", "BASE", os.str() });
	}

	units_on_field.push_back(std::move(unit));
	return nullptr;

}

void GameField::addUnitRaw(std::unique_ptr<Unit> unit) {

	units_on_field.push_back(std::move(unit));

}

Unit* GameField::whoInPosition(int x, int y) {

	for (Iterator it = begin(); it != end(); ++it) {
		if (it->x() == x && it->y() == y) return &*it;
	}
	return nullptr;
}

const Unit* GameField::whoInPosition(int x, int y) const {

	for (ConstIterator it = begin(); it != end(); ++it) {
		if (it->x() == x && it->y() == y) return &*it;
	}
	return nullptr;
}


bool GameField::removeUnitInPosition(int x, int y) {

	for (auto it = units_on_field.begin(); it != units_on_field.end(); it++) {
		if ((*it)->x() == x && (*it)->y() == y) {
			(*it)->notifyDestroyed();
			units_on_field.erase(it);
			return true;
		}
	}
	return false;
}

void GameField::NextTurn() {
	for (auto it = units_on_field.begin(); it != units_on_field.end(); it++) {
		(*it)->updateEffects();
		applyTileEffects(**it);
		(*it)->refreshMoveSpeed();
	}
}

bool GameField::removeUnitByIndex(std::size_t ind) {
	if (!isValidIndex(ind)) return false;
	units_on_field.erase(units_on_field.begin() + static_cast<std::ptrdiff_t>(ind));
	return true;
}

Unit* GameField::findById(int id) {
	for (const auto& u : units_on_field) {
		if (u->id() == id) return u.get();
	}
	return nullptr;
}

const Unit* GameField::findById(int id) const {
	for (const auto& u : units_on_field) {
		if (u->id() == id) return u.get();
	}
	return nullptr;
}


int GameField::getIdByPosition(int x, int y) {
	auto u = whoInPosition(x, y);
	return u ? u->id() : -1;
}

bool GameField::moveUnit(int from_x, int from_y, int to_x, int to_y) {


	Unit* u = whoInPosition(from_x, from_y);

	if (logger_) {
		std::ostringstream os;
		os << *u << "moved to (" << to_x << "," << to_y << ")";
		logger_->log({ LogEvent::getCurrentTime(), "INFO", "UNIT", os.str()});
	}

	u->setPosition(to_x, to_y);
	


	applyTileEffects(*u);



	if (!u->isAlive()) { removeUnitInPosition(to_x, to_y); return true; }

	if (NeutralObjects* obj = neutralObjectAt(to_x, to_y)) {
		if (obj->trigerType() == TrigerType::onEnter) {
			obj->applyTo(*u);
			if (obj->isConsumed() == true) removeNeutralObjectAt(to_x, to_y);
			if (!u->isAlive()) removeUnitInPosition(to_x, to_y);
		}

	}
	return true;

}

int GameField::generateRandomNumber1_100() {
	static std::mt19937 gen(std::random_device{}());
	std::uniform_int_distribution<> distrib(1, 100);
	return distrib(gen);
}

bool GameField::attackUnit(Unit& attacker, Unit& target) {
	attacker.attackUnit(target);
	if (!target.isAlive()) {
		removeUnitInPosition(target.x(), target.y());
	}
	return true;
}


bool GameField::healUnitAt(int healer_x, int healer_y, int target_x, int target_y) {

	Unit* healerUnit = whoInPosition(healer_x, healer_y);
	Unit* target = whoInPosition(target_x, target_y);

	auto* healer = dynamic_cast<CanHeal*>(healerUnit);
	if (!healer) return false;  

	healer->heal(*target);
	return true;
}

bool GameField::hexUnitAt(int hexer_x, int hexer_y, int target_x, int target_y) {

	Unit* hexerUnit = whoInPosition(hexer_x, hexer_y);
	Unit* target = whoInPosition(target_x, target_y);

	auto* hexer = dynamic_cast<CanHex*>(hexerUnit);

	hexer->hex(*target);
	return true;
}

bool GameField::addBase(std::unique_ptr<Base> base, int x, int y){
	if (!base || !inBounds(x, y) || !isCellFree(x, y)) return false;
	base->setPosition(x, y);
	bases_.push_back(std::move(base));
	return true;
}

const std::vector<std::unique_ptr<Base>>& GameField::getBases() const {
	return bases_;
}

std::vector<std::unique_ptr<Base>>& GameField::getBases() {
	return bases_;
}

const std::vector<std::unique_ptr<NeutralObjects>>& GameField::getNeutralObjects() const {
	return neutral_objects_;
}

const std::vector<std::unique_ptr<Building>>& GameField::getBuildings() const {
	return building_;
}

const Terrain* GameField::getTerrain(int x, int y) const {
	if (!inBounds(x, y)) return nullptr;
	return terrain_map[y][x].get();
}

Terrain* GameField::getTerrain(int x, int y){
	if (!inBounds(x, y)) return nullptr;
	return terrain_map[y][x].get();
}

bool GameField::setTerrain(std::unique_ptr<Terrain> ter, int x, int y){
	if (!inBounds(x, y) || !ter) return false;
	terrain_map[y][x] = std::make_unique<TerrainProxy>(std::move(ter));
	return true;
}

void GameField::applyTileEffects(Unit& unit) {

	const Terrain* t = getTerrain(unit.x(), unit.y());
	if (!t) return;
	auto effects = t->createTileEffect(unit.unitType(), unit.isFlying());
	for (auto& ef : effects) {
		if (logger_) {
			std::ostringstream os;
			os << "Tile apply effect " << ef->getStatusName();
			logger_->log({ LogEvent::getCurrentTime(), "INFO", "ENV", os.str() });
		}
		unit.addEffect(std::move(ef));
	}
}


bool GameField::addNeutralObject(std::unique_ptr<NeutralObjects> obj) {
	if (!obj || !inBounds(obj->x(),obj->y())) return false;
	obj->setLogger(logger_);
	neutral_objects_.push_back(std::move(obj));
	return true;
}

bool GameField::addBuilding(std::unique_ptr<Building> b) {
	building_.push_back(std::move(b));
	return true;
}

NeutralObjects* GameField::neutralObjectAt(int x, int y) {
	for (auto& o : neutral_objects_) {
		if (o->x() == x && o->y() == y) return o.get();
	}
	return nullptr;
}

const Building* GameField::buildingAt(int x, int y) const {
	for (auto& b : building_) {
		if (b->x() == x && b->y() == y) return b.get();
	}
	return nullptr;
}

const Base* GameField::baseAt(int x, int y) const {
	for (auto& b : bases_) {
		if (b->x() == x && b->y() == y) return b.get();
	}
	return nullptr;
}

bool GameField::removeNeutralObjectAt(int x, int y) {
	for (auto it = neutral_objects_.begin(); it != neutral_objects_.end(); ++it) {
		if ((*it)->x() == x && (*it)->y() == y) {
			neutral_objects_.erase(it);
			return true;
		}
	}
	return false;
}

void GameField::cleanEmptyNeurtalObjects() {
	neutral_objects_.erase(
		std::remove_if(neutral_objects_.begin(), neutral_objects_.end(),
			[](const std::unique_ptr<NeutralObjects>& o) {
				return o->isConsumed();
			}),
		neutral_objects_.end());
}

const NeutralObjects* GameField::neutralObjectAt(int x, int y) const {
	for (const auto& o : neutral_objects_) {
		if (o->x() == x && o->y() == y) return o.get();
	}
	return nullptr;
}


bool GameField::interactWithObjectAt(int x, int y) {

	Unit* u = whoInPosition(x, y);

	NeutralObjects* obj = neutralObjectAt(x, y);
	if (!obj || obj->trigerType() != TrigerType::onCommand) return false;

	obj->applyTo(*u);

	if (obj->isConsumed() == true) removeNeutralObjectAt(x, y);

	return true;
}


int GameField::range(int from_x, int from_y, int to_x, int to_y) const {
	return std::max(std::abs(from_x - to_x), std::abs(from_y - to_y));
}

