#pragma once
#include "UndeadUnits.h"

class Ghool:public UndeadUnits
{
public:
	Ghool();

	virtual Ghool* clone() const override;

	virtual void print() const override;
	virtual const char* tellType() const override;

private:
};

class GhoolCreator :public UnitCreator
{
public:
	GhoolCreator();
	virtual Ghool* createUnit() const override;
	virtual  unsigned int getValue() const;
	virtual const std::string& getUnitType() const override;

};