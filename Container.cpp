#include "Container.h"
#include <iostream>
#include "CommanderOfAlive.h"
#include "CommanderOfUndead.h"

Container::Container(unsigned int capacity)
{
	try
	{
		units.reserve(capacity);
	}
	catch (...)
	{
		units.clear();
		throw "Error";
	}
	for (size_t i = 0; i < capacity; i++)
	{
		units.push_back(nullptr);
	}
	this->count = 0;
	this->capacity = capacity;
}

Container::Container(const Container& other)
{
	try
	{
		units.reserve(other.capacity);
	}
	catch (const std::exception&)
	{
		units.clear();
		throw "Error";
	}
	
	for (size_t i = 0; i < other.capacity; i++)
	{
		if (other.units[i] != nullptr)
		{
			try
			{
				units[i] = other.units[i]->clone();
			}
			catch (...)
			{
				for (size_t j = 0; j < i; j++)
				{
					delete units[i];
					units[i] = nullptr;
				}
				units.clear();
				throw "Error";
			}
		}	
	}
	this->count = other.count;
	this->capacity = other.capacity;
}

Container& Container::operator=(const Container& other)
{
	if (this != &other)
	{
		std::vector<Unit*> dummy;
		dummy.reserve(other.capacity);
		for (size_t i = 0; i < other.capacity; i++)
		{
			if (other.units[i] != nullptr)
			{
				try
				{
					units[i] = other.units[i]->clone();
				}
				catch (...)
				{
					for (size_t j = 0; j < i; j++)
					{
						delete units[i];
						units[i] = nullptr;
					}
					units.clear();
					throw "Error";
				}
			}
		}
		this->units = dummy;
		this->count = other.count;
		this->capacity = other.capacity;
	}
	return *this;
}

Container::~Container()
{
	for (size_t i = 0; i < capacity; i++)
	{
		delete units[i];
		units[i] = nullptr;
	}
	units.clear();
}

unsigned int Container::getCount() const
{
	return count;
}

unsigned int Container::getCapacity() const
{
	return capacity;
}

unsigned int Container::getCountOfHealers() const
{
	unsigned int counter = 0;
	for (size_t i = 0; i < capacity; i++)
	{
		if (units[i] != nullptr && units[i]->areYouHealer() == 1)
		{
			++counter;
		}

	}
	return counter;
}

unsigned int Container::getCountOfRevivers() const
{
	unsigned int counter = 0;
	for (size_t i = 0; i < capacity; i++)
	{
		if (units[i] != nullptr && units[i]->areYouReviver() == 1)
		{
			++counter;
		}

	}
	return counter;
}

void Container::removeDeadUnit()
{
	for (size_t i = 0; i < capacity; i++)
	{
		if (units[i]->areYouAlive() == 0)
		{
			delete units[i];
			units[i] = nullptr;
			return;
		}
	}
}

void Container::addUnit(Unit* unit)
{
	if (count >= capacity)
	{
		resize();
	}
	for (size_t i = 0; i < capacity; i++)
	{
		if (unit == units[i])
		{
			std::cout << "This unit is already included. \n";
			return;
		}
	}
    
	for (size_t i = 0; i < capacity; i++)
	{
		if (units[i] == nullptr)
		{
			units[i] = unit;
			++count;
			return;
		}
	}
}

void Container::printInformationForUnit(unsigned int index) const
{
	if (index >= count)
	{
		std::cout << "Out of range\n";
		return;
	}
	units[index]->print();

}

void Container::destroyAllDeadUnits()
{
	if (count > capacity)
	{
		for (size_t i = count - 1; i >= capacity; i--)
		{
			if (units[i] != nullptr && units[i]->areYouAlive() == 1)
			{
				for (size_t j = 0; j < capacity; j++)
				{
					if (units[j] == nullptr || units[j]->areYouAlive() == 0)
					{
						delete units[j];
						units[j] = nullptr;
						units[j] = units[i];
						--count;
					}
				}
			}
			else if (units[i] != nullptr && units[i]->areYouAlive() == 0)
			{
				delete units[i];
				units[i] = nullptr;
				--count;
			}
		}
	}
	

	for (size_t i = 0; i < capacity; i++)
	{
		if (units[i] != nullptr && units[i]->areYouAlive() == 0)
		{
			delete units[i];
			units[i] = nullptr;
			--count;
		}
	}
}

bool Container::isThatNameIsUnique(const std::string& name)
{
	for (size_t i = 0; i < count; i++)
	{
		if (units[i]->areYouCommander() == true && units[i]->tellTeam() == "Alive"
			&& dynamic_cast<CommanderOfAlive*>(units[i])->getName() == name)
		{
			return 0;
		}
		if (units[i]->areYouCommander() == true && units[i]->tellTeam() == "Undead"
			&& dynamic_cast<CommanderOfUndead*>(units[i])->getName() == name)
		{
			return 0;
		}
	}
	return true;
}

bool Container::checkIsUnitThere(const Unit* unit)
{
	for (size_t i = 0; i < capacity; i++)
	{
		if (unit == units[i])
		{
			return true;
		}
	}
	return false;
}

Unit* Container::getUnitByIndex(unsigned int index)
{
	if (index >= capacity)
	{
		std::cout << "Index is out of range.\n";
		return nullptr;
	}
	return units[index];
}

const Unit* Container::getUnitByIndex(unsigned int index) const
{
	if (index >= capacity)
	{
		std::cout << "Index is out of range.\n";
		return nullptr;
	}
	return units[index];
}

void Container::loadUnitsInFile(std::ofstream& file) const
{
	for (size_t i = 0; i < capacity; i++)
	{
		if (units[i] != nullptr && units[i]->areYouAlive() == 1 && units[i]->areYouCommander() == 1)
		{
			units[i]->writeToFile(file);
		}
	}
}

void Container::resize()
{
	try
	{
		units.resize(capacity * 2);
	}
	catch (...)
	{
		throw "Error";
	}
	capacity *= 2;
}

void Container::printHealers() const
{
	unsigned int counter = 0;
	for (size_t i = 0; i < capacity; i++)
	{
		if (units[i] != nullptr && units[i]->areYouHealer() == 1)
		{
			std::cout << counter << ". ";
			units[i]->print();
			++counter;
		}
		else if (units[i] != nullptr && units[i]->areYouHealer() == 1)
		{
			++counter;
		}
		
	}
}

void Container::printAllUnits() const
{
	unsigned int counter = 0;
	for (size_t i = 0; i < capacity; i++)
	{
		if (units[i] != nullptr)
		{
			std::cout << counter << ". ";
			units[i]->print();
			std::cout << std::endl;
			++counter;
		}
	}
}

void Container::cleanAllUnits()
{
	count = 0;
	for (size_t i = 0; i < capacity; i++)
	{
		units[i] = nullptr;
	}
}

Unit* Container::getUnitByNumber(unsigned int number)
{
	unsigned int m = std::max(count, capacity);
	unsigned int counter = number;
	if (counter >= m)
	{
		return nullptr;
	}
	for (size_t i = 0; i < m; i++)
	{
		if (counter == 0 && units[i] != nullptr)
		{
			return units[i];
		}
		if (units[i] != nullptr)
		{
			--counter;
		}
	}
	return nullptr;
}

Unit* Container::getBoss(const std::string& name)
{
	for (size_t i = 0; i < capacity; i++)
	{
		if (units[i] != nullptr && units[i]->areYouCommander() == 1 && units[i]->getName()==name)
		{
			return units[i];
		}
	}
	return nullptr;
}
