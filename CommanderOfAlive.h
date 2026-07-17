#pragma once
#include <string>
#include "AliveUnits.h"

class CommanderOfAlive:public AliveUnits
{
public:
	CommanderOfAlive(const std::string& name, unsigned int health, unsigned int damage, unsigned int value,
		ArmorType arm, unsigned int strikesHealth);
	CommanderOfAlive(const CommanderOfAlive& other);
	CommanderOfAlive& operator=(const CommanderOfAlive& other);
	~CommanderOfAlive();
	static unsigned int getCountOfCommanderType();

	virtual void print() const override;
	virtual const char* tellType() const = 0;
	virtual bool areYouCommander() const override;
	virtual const std::string& getName() const override;

private:
	std::string name;
	static unsigned int countOfCommanderType;
};

