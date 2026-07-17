#pragma once
#include "AliveUnits.h"

class FootSoldier:public AliveUnits
{
public:
	FootSoldier();

	virtual FootSoldier* clone() const override;

	virtual void print() const override;
	virtual const char* tellType() const override;
private:


};

class FootSoldierCreator :public UnitCreator
{
public:
	FootSoldierCreator();
	virtual FootSoldier* createUnit() const override;
	virtual  unsigned int getValue() const;
	virtual const std::string& getUnitType() const override;

};
