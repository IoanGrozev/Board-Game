#pragma once
#include "UndeadUnits.h"
#include "Arena.h"

class Necromancer:public UndeadUnits
{
public:
	Necromancer();

	virtual void getRoundBonus() override;

	virtual Necromancer* clone() const override;

	virtual void print() const override;
	virtual const char* tellType() const override;
	virtual bool areYouSpawner() const override;
	virtual void spawnUnit(Arena* arena) const override;
	virtual void readFromFile(std::ifstream& file) override;

private:
	mutable unsigned int mana;
};

class NecromancerCreator :public UnitCreator
{
public:
	NecromancerCreator();
	virtual Necromancer* createUnit() const override;
	virtual  unsigned int getValue() const;
	virtual const std::string& getUnitType() const override;
};