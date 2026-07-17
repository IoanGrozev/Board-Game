#pragma once
#include "CommanderOfAlive.h"

class BladesDancer :public CommanderOfAlive
{
public:
	BladesDancer(const std::string& name);
	BladesDancer(const BladesDancer& other);
	BladesDancer& operator=(const BladesDancer& other) = default;
	~BladesDancer();

	virtual void writeToFile(std::ofstream& file) override;

	virtual BladesDancer* clone() const override;

	virtual void print() const override;
	virtual const char* tellType() const override;
	virtual unsigned int getCountOfUnitsOfThatType() const override;

	static unsigned int getCountOfBladeDancers();
private:
	static unsigned int countOfBladeDancers;

};

class BladeDancerCreator :public UnitCreator
{
public:
	BladeDancerCreator();
	virtual BladesDancer* createUnit(const std::string& name) const override;
	virtual const std::string& getUnitType() const override;
};