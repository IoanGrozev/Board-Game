#pragma once
#include "Base.h"

class BaseOfUndead:public Base
{
public:
	BaseOfUndead(unsigned int money, unsigned int capacity);
	virtual void buyUnit(const std::string& typeOfUnit) override;
	virtual void loadCommander(const std::string& name, const std::string& type) override;
	virtual void addUnits(Unit* unit) override;
	virtual void sendUnitToArena(unsigned int index) override;
	virtual void sendUnitToArena(Unit* unit) override;
	virtual void sendUnitsToArena() override;
	virtual unsigned int baseProcessing() override;
	virtual void buyUnits() override;
};

