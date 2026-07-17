#pragma once
#include "UndeadUnits.h"

class Skelet:public UndeadUnits
{
public:
	Skelet();

	virtual Skelet* clone() const override;

	virtual void print() const override;
	virtual const char* tellType() const override;
	
private:


};

class SkeletCreator :public UnitCreator
{
public:
	SkeletCreator();
	virtual Skelet* createUnit() const override;
	virtual  unsigned int getValue() const;
	virtual const std::string& getUnitType() const override;
};