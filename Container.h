#pragma once
#include "Unit.h"
#include <vector>

class Container
{
public:


	Container(unsigned int capacity);
	Container(const Container& other);
	Container& operator=(const Container& other);
	~Container();

	unsigned int getCount() const;
	unsigned int getCapacity() const;
	unsigned int getCountOfHealers() const;
	unsigned int getCountOfRevivers() const;

	bool isThatNameIsUnique(const std::string& name);
	bool checkIsUnitThere(const Unit* unit);
	void removeDeadUnit();
	void addUnit(Unit* unit);
	void printInformationForUnit(unsigned int index)const;
	void destroyAllDeadUnits();
	void printHealers() const;
	void printAllUnits() const;
	void cleanAllUnits();
	Unit* getUnitByIndex(unsigned int index);
	Unit* getUnitByNumber(unsigned int number);
	Unit* getBoss(const std::string& name);
	const Unit* getUnitByIndex(unsigned int index) const;
	void loadUnitsInFile(std::ofstream& file)const;
	void resize();
	

private:
	std::vector<Unit*> units;
	unsigned int count;
	unsigned int capacity;
};

