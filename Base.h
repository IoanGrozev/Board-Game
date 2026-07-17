#pragma once
#include "UnitsFactory.h"
#include "Container.h"

class Arena;

class Base
{
public:
	Base(unsigned int money, unsigned int capacityOfNormalUnits);
	Base(const Base& other) = delete;
	Base& operator=(const Base& other) = delete;
	~Base() = default;

	void getBonus();
	const Unit* getUniteByIndex(unsigned int index) const;
	Unit* getUniteByIndex(unsigned int index);
	Unit* getUniteByNumber(unsigned int number);
	Unit* getBoss(const char* name);
	unsigned int getCountOfUnits()const;
	unsigned int getCapacityOfAllUnits()const;
	unsigned int getCapacityOfUnits()const;
	unsigned int getGold()const;

	bool checkIsUnitThere(const Unit* unit);
	bool isNameUnique(const std::string& name);

	virtual void buyUnits() = 0;
	virtual void buyUnit(const std::string& typeOfUnit) = 0;
	virtual void addUnits(Unit* unit);
	virtual void loadCommander(const std::string& name, const std::string& type) = 0;
	virtual void sendUnitToArena(unsigned int index) = 0;
	virtual void sendUnitToArena(Unit* unit) = 0;
	virtual void sendUnitsToArena() = 0;
	virtual unsigned int baseProcessing() = 0;
	virtual void loadUnitsInFile(std::ofstream& file) const;

	void removeDeadUnit();
	void setArena(Arena* arena);
	void printAllUnits()const;
	void removeCommanderFromFactory();
	

	unsigned int getCountOfNormalUnits() const;
	unsigned int getCapacityOfNormalUnits() const;

protected:
	 UnitsFactory factory;
	 Arena* arena = nullptr;
	 unsigned int money;
	 void destroyAllDeadUnits();
private:
	unsigned int countOfNormalUnits;
	unsigned int capacityOfNormalUnits;
	unsigned int capacityOfAllUnits;
	Container container;
	
	
};

