#pragma once

#include <memory>
#include <vector>
#include <cstddef>
#include "CanHeal.h"
#include "CanHex.h"
#include "Unit.h"
#include "Base.h"
#include "Terrain.h"
#include "TerrainProxy.h"
#include "NeutralObjects.h"
#include "enumTrigerType.h"
#include "Building.h"
#include "enumBuildingType.h"

class GameField {

	private:

		int width_field;
		int height_field;

		int max_units;

		int unit_id_count = 0;
		
		std::shared_ptr<ILogger> logger_;

		std::vector<std::unique_ptr<Unit>> units_on_field;
		std::vector<std::unique_ptr<Base>> bases_;
		std::vector<std::unique_ptr<Building>> building_;
		std::vector<std::vector<std::unique_ptr<Terrain>>> terrain_map;
		std::vector<std::unique_ptr<NeutralObjects>> neutral_objects_;

		bool isValidIndex(std::size_t ind) const {
			return ind < units_on_field.size();
		}
		void swap(GameField& other) noexcept;

	public :


		GameField(int width, int height, int max_units);

		GameField(const GameField& other);              
		GameField(GameField&& other) noexcept;          
		GameField& operator=(const GameField& other);   
		GameField& operator=(GameField&& other) noexcept;
		~GameField() = default;

		bool inBounds(int x, int y) const;

		bool isCellFree(int x, int y) const;

		int maxUnits() const {
			return max_units;
		}

		int unitIdCount() const {
			return unit_id_count;
		}

		int getWidth() const {
			return width_field;
		}

		int getHeight() const {
			return height_field;
		}

		int getMaxUnits() const {
			return max_units;
		}



		std::size_t getCountUnits() const {
			return units_on_field.size();
		}

		bool isEmpty() const {
			return units_on_field.empty();
		}

		void NextTurn();

		void setLogger(std::shared_ptr<ILogger> logger) { logger_ = logger; }

		bool checkAddUnit(int x, int y);

		std::unique_ptr<Unit> addUnitOnField(std::unique_ptr<Unit> unit, int x, int y);

		void addUnitRaw(std::unique_ptr<Unit> unit);

		void setUnitIdCount(int c) {
			unit_id_count = c;
		}
		
		bool removeUnitInPosition(int x, int y);

		bool removeUnitByIndex(std::size_t index);

		Unit* findById(int id);

		const Unit* findById(int id) const;

		int getIdByPosition(int x, int y);

		const Unit* whoInPosition(int x, int y) const; 

		Unit* whoInPosition(int x, int y);

		bool moveUnit(int from_x, int from_y, int to_x, int to_y);

		int range(int from_x, int from_y, int to_x, int to_y) const;

		static int generateRandomNumber1_100();

		bool attackUnit(Unit& attacker, Unit& target);

		bool healUnitAt(int healer_x, int healer_y, int target_x, int target_y);

		bool hexUnitAt(int hexer_x, int hexer_y, int target_x, int target_y);

		bool addBase(std::unique_ptr<Base> base, int x, int y);

		const std::vector<std::unique_ptr<Base>>& getBases() const;

		std::vector<std::unique_ptr<Base>>& getBases();

		const Terrain* getTerrain(int x, int y) const;

		Terrain* getTerrain(int x, int y);
		
		bool setTerrain(std::unique_ptr<Terrain>, int x, int y);

		const std::vector<std::unique_ptr<NeutralObjects>>& getNeutralObjects() const;

		const std::vector<std::unique_ptr<Building>>& getBuildings() const;

		bool addNeutralObject(std::unique_ptr<NeutralObjects> obj);

		bool addBuilding(std::unique_ptr<Building> b);

		bool removeNeutralObjectAt(int x, int y);

		void cleanEmptyNeurtalObjects();

		NeutralObjects* neutralObjectAt(int x, int y);

		const NeutralObjects* neutralObjectAt(int x, int y) const;

		const Building* buildingAt(int x, int y) const;

		const Base* baseAt(int x, int y) const;

		bool interactWithObjectAt(int unit_x, int unit_y);

		void applyTileEffects(Unit& unit);

		class Iterator {

		private:

			std::vector<std::unique_ptr<Unit>>::iterator iter_;

		public:
			using iterator_category = std::forward_iterator_tag;
			using value_type = Unit;
			using difference_type = std::ptrdiff_t;
			using pointer = Unit*;
			using reference = Unit&;

			explicit Iterator(std::vector<std::unique_ptr<Unit>>::iterator iter) : iter_(iter) {}
			reference operator*() const { return **iter_; }
			pointer operator->() const { return iter_->get(); }
			Iterator& operator++() { ++iter_;  return *this; }
			Iterator operator++(int) { Iterator tmp = *this; ++iter_; return tmp; }
			bool operator==(const Iterator& a) const { return iter_ == a.iter_; }
			bool operator!=(const Iterator& a) const { return iter_ != a.iter_; }

		};

		Iterator begin() { return Iterator(units_on_field.begin()); }
		Iterator end() { return Iterator(units_on_field.end()); }

		class ConstIterator {

		private:

			std::vector<std::unique_ptr<Unit>>::const_iterator iter_;

		public:
			using iterator_category = std::forward_iterator_tag;
			using value_type = Unit;
			using difference_type = std::ptrdiff_t;
			using pointer = const Unit*;
			using reference = const Unit&;

			explicit ConstIterator(std::vector<std::unique_ptr<Unit>>::const_iterator iter) : iter_(iter) {}
			reference operator*() const { return **iter_; }
			pointer operator->() const { return iter_->get(); }
			ConstIterator& operator++() { ++iter_;  return *this; }
			ConstIterator operator++(int) { ConstIterator tmp = *this; ++iter_; return tmp; }
			bool operator==(const ConstIterator& a) const { return iter_ == a.iter_; }
			bool operator!=(const ConstIterator& a) const { return iter_ != a.iter_; }

		};

		ConstIterator begin() const { return ConstIterator(units_on_field.cbegin()); }
		ConstIterator end() const { return ConstIterator(units_on_field.cend()); }


};










