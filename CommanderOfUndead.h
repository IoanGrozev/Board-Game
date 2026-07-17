#pragma once
#include <string>
#include "UndeadUnits.h"

class CommanderOfUndead:public UndeadUnits
{
public:
	CommanderOfUndead(const std::string& name,unsigned int health, unsigned int damage, unsigned int value,
		ArmorType arm, unsigned int strikesHealth);
	CommanderOfUndead(const CommanderOfUndead& other);
	CommanderOfUndead& operator=(const CommanderOfUndead& other);
	~CommanderOfUndead();
	static unsigned int getCountOfCommandersOfType();

	virtual void print() const override;
	virtual const char* tellType() const = 0;
	virtual bool areYouCommander() const override;
	virtual const std::string& getName() const override;

private:
	std::string name;
	static unsigned int countOfCommanders;
};

