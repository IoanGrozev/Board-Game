#pragma once
#include <iostream>
#include "Container.h"
#include "BaseOfAlive.h"
#include "BaseOfUndead.h"



class Arena
{
public:
	
	static Arena* getArena(unsigned int capacity, BaseOfAlive* baseOfAlive, BaseOfUndead* baseOfUndead);
	static Arena* getArena();
	~Arena();

	unsigned int getCountOfAliveUnits() const;
	unsigned int getCountOfUndeadUnits() const;
	unsigned int getDeadAliveUnits() const;
	unsigned int getDeadUndeadUnits() const;
	unsigned int getCountOfAliveHealers() const;
	unsigned int getCountOfUndeadHealers() const;
	unsigned int getCountOfAliveRevivers() const;
	unsigned int getCountOfUndeadRevivers() const;
	unsigned int getCountOfSurvivedAliveUnits() const;
	unsigned int getCountOfSurvivedUndeadUnits() const;


	bool checkIfUnitIsDeadInThatRound(const Unit* unit) const;
	void clearDeadUnitsForThisRound();
	void clearUnitsOfTwoArmies();

	void addUnitToAliveArmy(Unit* unit);
	void addUnitToUndeadUnit(Unit* unit);

	unsigned int attackOfAlive(unsigned int indexAttacker, unsigned int indexDeffender);
	unsigned int attackOfUndead(unsigned int indexAttacker, unsigned int indexDeffender);

	void healOfAlive(unsigned int indexOfHealer, unsigned int indexOfHealed);
	void healOfUndead();

	void printHealersFromAlive() const;
	void printHealersFromUnead() const;

	void printAliveArmy() const;
	void printUndeadArmy() const;

	void includeUnitInBattleFieldOfAlive(Unit* unit);
	void includeUnitInBattleFieldOfUndead(Unit* unit);

	void removeDeadUnitFromTheAlive();
	void removeDeadUnitFromTheUndead();

	void reviveUnitFromAlives(unsigned int specialUnit, unsigned int dead);
	void reviveUnitFromUndead();

	void giveBonusToAliveTeam();
	void giveBonusToUndead();

	void spawningUnitsOfUndead();

	bool isThereDeadAliveUnitsThatRound() const;
	bool isThereDeadUndeadUnitsThatRound() const;

private:
	static Arena* arena;
	Arena(unsigned int capacity, BaseOfAlive* baseOfAlive, BaseOfUndead* baseOfUndead);
	
	Arena(const Arena& other) = delete;
	Arena& operator=(const Arena& other) = delete;
	
	BaseOfAlive* baseOfAlive;
	BaseOfUndead* baseOfUndead;

	std::vector<Unit*> deadUnitsForThisRound;

	Container aliveArmy;
	Container undeadArmy;

	unsigned int deadAliveUnits = 0;
	unsigned int deadUndeadUnits = 0;
};

