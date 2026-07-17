#pragma once
#include "AliveUnits.h"

class Knight:public AliveUnits
{
public:
	Knight();

	virtual Knight* clone() const override;


	virtual void print() const override;
	virtual const char* tellType() const override;
	virtual void getAttackedBy(const Unit* other) override;

private:

};

class KnightCreator :public UnitCreator
{
public:
	KnightCreator();
	virtual Knight* createUnit() const override;
	virtual  unsigned int getValue() const;
	virtual const std::string& getUnitType() const override;
};
