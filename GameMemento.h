#pragma once
#include <string>
#include <vector>
#include <map>

struct UnitData {
	std::string type;
	int id;
	int hp, maxhp, armorhp, armoreff;
	int damage, range, dmgtype, evasion;
	int msCur, msMax, x, y;
	std::map<std::string, int> effects;
};

struct BaseData {
	int maxHp, curHp, armorEff;
	int max_units;
	int wood, metal, magic;
	int x, y;
	std::vector<std::string> researched;
	std::vector<int> unitsIds;
};

struct MapData {
	int width, height;
	int max_units;
	std::vector<std::vector<int>> TerrainType;
};

struct NeutralObjectsData {
	std::string type;
	int x, y, count;
	std::map<std::string,int> params;
};

struct BuildingData {
	std::string type;
	int x, y;
};

struct GameProgressData {
	int unitIdCount;
};

class GameMemento {
public:

	std::vector<UnitData> units;
	std::vector<BaseData> bases;
	MapData map;
	std::vector<NeutralObjectsData> objects;
	std::vector<BuildingData> buildings;
	GameProgressData progress;
	int version = 1;
	unsigned int checksum = 0;

};