#include "Knight.h"
#include "DeadKnight.h"
#include "Arena.h"
#include <iostream>

const unsigned int HEALTH = 835;
const unsigned int DAMAGE = 45;
const unsigned int VALUE = 700;
const unsigned int STRIKES_LIVE_OF_SHIELD = 10;

Knight::Knight():AliveUnits(HEALTH, DAMAGE, VALUE, ArmorType::HEAVY, STRIKES_LIVE_OF_SHIELD)
{

}

Knight* Knight::clone() const
{
    return new Knight(*this);
}

void Knight::print() const
{
    std::cout << "Type: " << tellType()<<std::endl;
    AliveUnits::print();
}

const char* Knight::tellType() const
{
    return "Knight";
}

void Knight::getAttackedBy(const Unit* other)
{
	if (getArmorStrikesHealth() > 0)
	{
		double percentage = (double)getArmorStrikesHealth() / 100.0;
		if (getHealth() <= other->getDamage() - (other->getDamage() * percentage))
		{
			unsigned int number = rand() % 4;
			if (number == 2)
			{
				std::cout << "There is new dead knight. Write name of this unit. n\ ";
				std::string name;
				try
				{
					name = "DeadKnight";
					name += std::to_string(DeadKnight::getCountOfDeadKnight());
				}
				catch (...)
				{
					std::cout << "There is problem dead knight wasnt created. n\ ";
					return;
				}

					DeadKnight* deadKnight = new(std::nothrow) DeadKnight(name);
					
					if (deadKnight != nullptr)
					{
						if(Arena::getArena()!=nullptr)
						(Arena::getArena())->includeUnitInBattleFieldOfUndead(deadKnight);
					}
					else
					{
						std::cout << "There is problem dead knight wasnt created. n\ ";
					}
			}
		}
	}
	else if (getHealth() <= other->getDamage())
	{
		unsigned int number = rand() % 4;
		if (number == 2)
		{
			std::cout << "There is new dead knight. Write name of this unit. n\ ";
			char name[64];
			std::cin >> name;

			DeadKnight* deadKnight = new(std::nothrow) DeadKnight(name);

			if (deadKnight != nullptr)
			{
				if (Arena::getArena() != nullptr)
					(Arena::getArena())->includeUnitInBattleFieldOfUndead(deadKnight);
			}
			else
			{
				std::cout << "There is problem dead knight wasnt created. n\ ";
			}


		}
	}
	Unit::getAttackedBy(other);
}

KnightCreator::KnightCreator():UnitCreator("Knight",700,0)
{
}

Knight* KnightCreator::createUnit() const
{
    return new Knight();
}

 unsigned int KnightCreator::getValue() const
{
    return value;
}

 const std::string& KnightCreator::getUnitType() const
 {
	 return UnitCreator::getUnitType();
 }
