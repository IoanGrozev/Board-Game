#include "Game.h"
#include "Lich.h"



Game::~Game()
{
	delete arena;
	arena = nullptr;
}




unsigned int Game::attackOfAliveTeam()
{
	unsigned int countOfAliveUnits = arena->getCountOfAliveUnits();
	unsigned int counter = countOfAliveUnits;
	unsigned int** numbers = new(std::nothrow) unsigned int* [countOfAliveUnits];
	if (numbers == nullptr)
	{
		throw "Error";
	}
	for (size_t i = 0; i < countOfAliveUnits; i++)
	{
		numbers[i] = new(std::nothrow) unsigned int;
		if (numbers[i] == nullptr)
		{
			for (size_t j = 0; j < i; j++)
			{
				delete numbers[j];
			}
			delete[] numbers;
			throw "Error";
		}
		*numbers[i] = i;
	}
	char buff[64];
	while (true)
	{
		std::cout << "Choose command: Attack, End, Print-Base,Print-Other,Save,Exit: ";
		std::cin >> buff;
		if (strcmp(buff, "Attack") == 0)
		{
			unsigned int attacker;
			unsigned int deffender;
			std::cout << "Choose number of your attacker: ";
			std::cin >> attacker;
			std::cout << "Choose number of other team deffender: ";
			std::cin >> deffender;
			if (numbers[attacker] == nullptr)
			{
				std::cout << "This player was in fight before. \n";
				continue;
			}
			unsigned int result = arena->attackOfAlive(attacker, deffender);
			if (result == 0)
			{
				continue;
			}
			else if (result == 1)
			{
				numbers[attacker] = nullptr;
			}
		}
		else if (strcmp(buff, "End")==0)
		{
			for (size_t i = 0; i < countOfAliveUnits; i++)
			{
				delete numbers[i];
			}
			delete[] numbers;
			return 1;
		}
		else if (strcmp(buff, "Save") == 0)
			{
				saveGame();
			}
		else if (strcmp(buff, "Print-Base")==0)
		{
			arena->printAliveArmy();
		}
		else if (strcmp(buff, "Print-Other") == 0)
		{
			arena->printUndeadArmy();
		}
		else if (strcmp(buff, "Exit") == 0)
		{
			return 0;
		}
		else
		{
			std::cout << "Invalid command. \n";
		}
	}
	return 1;

}

void Game::attackOfUndeadTeam()
{
	unsigned int countOfUndeadUnits = arena->getCountOfUndeadUnits();
	unsigned countOfAliveUnits = arena->getCountOfAliveUnits();
	if (countOfAliveUnits == 0)
	{
		return;
	}
	
	for (size_t i = 0; i < countOfUndeadUnits; i++)
	{
		unsigned int result = 0;
		while (result != 1)
		{
			result = arena->attackOfUndead(i, rand() % countOfAliveUnits);
		}
	}
	
	Lich::activatedMagicOff();
}

void Game::undeadHealingPhase()
{
	arena->healOfUndead();
}

void Game::undeadRevivePhase()
{
	arena->reviveUnitFromUndead();
}

void Game::undeadSpawningPhase()
{
	arena->spawningUnitsOfUndead();
}



void Game::saveGame() const
{
	char buff[64];
	std::cout << "Enter name of file. \n";
	std::cin >> buff;
	if (strcmp(buff, "RestartFile.txt") == 0)
	{
		std::cout << "This is used by game. You must choose other name. \n";
		return;
	}
	std::ofstream file(buff);
	if (!file)
	{
		std::cout << "Invalid file name. \n";
		return;
	}
	try
	{
		file << "SAVE" << std::endl;
		file << baseOfAlive.getGold()<<std::endl;
		file << baseOfUndead.getGold()<<std::endl;
		file << baseOfAlive.getCapacityOfUnits()<<std::endl;
		file << victoriesOfAlive<<std::endl;
		file << victoriesOfUndead<<std::endl;
		file << "AliveTeam" << std::endl;
		baseOfAlive.loadUnitsInFile(file);
		file << "UndeadTeam" << std::endl;
		baseOfUndead.loadUnitsInFile(file);
	}
	catch (...)
	{
		throw "Error";
		file.close();
	}
	file.close();
}

void Game::saveRestartFileOfGame() const
{
	std::ofstream file("RestartFile.txt");
	if (!file)
	{
		return;
	}
	try
	{
		file << "SAVE" << std::endl;
		file << baseOfAlive.getGold() << std::endl;
		file << baseOfUndead.getGold() << std::endl;
		file << baseOfAlive.getCapacityOfUnits() << std::endl;
		file << victoriesOfAlive << std::endl;
		file << victoriesOfUndead << std::endl;
		file << "AliveTeam" << std::endl;
		baseOfAlive.loadUnitsInFile(file);
		file << "UndeadTeam" << std::endl;
		baseOfUndead.loadUnitsInFile(file);
	}
	catch (...)
	{
		throw "Error";
		file.close();
	}
	file.close();
}

unsigned int Game::play()
{
	unsigned int number;
	unsigned int code;
	char answer[64];
	while (true)
	{
		code = baseOfAlive.baseProcessing();
		if (code == 0)
		{
			arena->clearUnitsOfTwoArmies();
			while (true)
			{
				std::cout << "Do you want to save the game before start ? : Yes|No \n";
				std::cin >> answer;
				if (strcmp(answer, "Yes") == 0)
				{
					saveGame();
					return 1;
				}
				else if (strcmp(answer, "No") == 0)
				{
					return 1;
				}
				else
				{
					std::cout << "You entered invalid command. \n";
				}
			}
		}
		baseOfUndead.baseProcessing();

		
		
		while (true)
		{
			std::cout << "Do you want to save the game before start ? : Yes|No \n";
			std::cin >> answer;
			if (strcmp(answer, "Yes") == 0)
			{
				saveGame();
				break;
			}
			else if (strcmp(answer, "No") == 0)
			{
				break;
			}
			else
			{
				std::cout << "You entered invalid command. \n";
			}
		}
		if (arena->getCountOfAliveUnits() == 0 && arena->getCountOfUndeadUnits() == 0)
		{
			std::cout << "The arena is empty and teams go to their bases. \n";
			continue;
		}
		attackOfUndeadTeam();
		number = checkForWinner(victoriesOfUndead,victoriesOfAlive);
		switch (number)
		{
		case 0:break;
		case -2:return 1; break;
		case -1:continue; break;	
		case 1:continue; break;
		case 2:return 1; break;
		}

		arena->clearDeadUnitsForThisRound();

		arena->giveBonusToAliveTeam();
		while (true)
		{
			char buff[64];
			std::cout << "Choose command:Revive,Heal,End,Save,Exit,Restart -> ";
			std::cin >> buff;
			if (strcmp(buff, "Revive") == 0)
			{
				aliveRevivePhase();
			}
			else if (strcmp(buff, "Heal") == 0)
			{
				aliveHealingPhase();
			}
			else if (strcmp(buff, "End") == 0)
			{
				break;
			}
			else if (strcmp(buff, "Save") == 0)
			{
				saveGame();
			}
			else if (strcmp(buff, "Restart") == 0)
			{
				while (true)
				{
					arena->clearUnitsOfTwoArmies();
					std::cout << "Do you want to save the game before start ? : Yes|No \n";
					std::cin >> answer;
					if (strcmp(answer, "Yes") == 0)
					{
						saveGame();
						return 0;
					}
					else if (strcmp(answer, "No") == 0)
					{
						return 0;
					}
					else
					{
						std::cout << "You entered invalid command. \n";
					}
				}
			}
			else if (strcmp(buff, "Exit") == 0)
			{
				arena->clearUnitsOfTwoArmies();
				while (true)
				{
					std::cout << "Do you want to save the game before start ? : Yes|No \n";
					std::cin >> answer;
					if (strcmp(answer, "Yes") == 0)
					{
						saveGame();
						return 1;
					}
					else if (strcmp(answer, "No") == 0)
					{
						return 1;
					}
					else
					{
						std::cout << "You entered invalid command. \n";
					}
				}
			}
			else
			{
				std::cout << "Invalid command: \n";
			}
		}
		code = attackOfAliveTeam();
		if (code == 0)
		{
			arena->clearUnitsOfTwoArmies();
			while (true)
			{
				std::cout << "Do you want to save the game before start ? : Yes|No \n";
				std::cin >> answer;
				if (strcmp(answer, "Yes") == 0)
				{
					saveGame();
					return 1;
				}
				else if (strcmp(answer, "No") == 0)
				{
					return 1;
				}
				else
				{
					std::cout << "You entered invalid command. \n";
				}
			}
		}
		arena->clearDeadUnitsForThisRound();

		arena->giveBonusToUndead();

		number = checkForWinner(victoriesOfUndead, victoriesOfAlive);
		switch (number)
		{
		case 0:break;
		case -2:return 1; break;
		case -1:continue; break;
		case 1:continue; break;
		case 2:return 1; break;
		}

		undeadHealingPhase();
		undeadRevivePhase();
		undeadSpawningPhase();

		while (true)
		{
			char buff[64];
			std::cout << "Choose command:Revive,Heal,End -> ";
			std::cin >> buff;
			if (strcmp(buff, "Revive") == 0)
			{
				aliveRevivePhase();
			}
			else if (strcmp(buff, "Heal") == 0)
			{
				aliveHealingPhase();
			}
			else if (strcmp(buff, "End") == 0)
			{
				break;
			}
			else
			{
				std::cout << "Invalid command: \n";
			}
		}

		code = attackOfAliveTeam();
		if (code == 0)
		{
			arena->clearUnitsOfTwoArmies();
			while (true)
			{
				std::cout << "Do you want to save the game before start ? : Yes|No \n";
				std::cin >> answer;
				if (strcmp(answer, "Yes") == 0)
				{
					saveGame();
					return 1;
				}
				else if (strcmp(answer, "No") == 0)
				{
					return 1;
				}
				else
				{
					std::cout << "You entered invalid command. \n";
				}
			}
		}
		arena->clearDeadUnitsForThisRound();

		arena->giveBonusToUndead();

		number = checkForWinner(victoriesOfUndead, victoriesOfAlive);
		switch (number)
		{
		case 0:baseOfAlive.getBonus(); baseOfUndead.getBonus(); arena->clearUnitsOfTwoArmies(); break;
		case -2:return 1; break;
		case -1:continue; break;
		case 1:continue; break;
		case 2:return 1; break;
		}
	}
	return 1;
}

void Game::aliveHealingPhase()
{
	char buff[64];
	while (true)
	{
		std::cout << "Choose command:Heal,Print, End ->  ";
		std::cin >> buff;
		if (strcmp(buff, "Heal") == 0)
		{
			unsigned int healer;
			unsigned int healed;
			std::cout << "Choose healer: ";
			std::cin >> healer;
			std::cout << "Choose unit to heal: ";
				std::cin >> healed;
				arena->healOfAlive(healer, healed);
		}
		else if (strcmp(buff, "Print") == 0)
		{
			arena->printAliveArmy();
		}
		else if (strcmp(buff, "End") == 0)
		{
			return;
		}
		else
		{
			std::cout << "Invalid command. \n";
		}
	}

}

void Game::aliveRevivePhase()
{
	char buff[64];
	while (true)
	{
		std::cout << "Choose command:Revive,Print, End -> ";
		std::cin >> buff;
		if (strcmp(buff, "Revive") == 0)
		{
			unsigned int reviver;
			unsigned int revived;
			std::cout << "Choose reviver: ";
			std::cin >> reviver;
			std::cout << "Choose unit to revive: ";
			std::cin >> revived;
			arena->reviveUnitFromAlives(reviver, revived);
		}
		else if (strcmp(buff, "Print") == 0)
		{
			arena->printAliveArmy();
		}
		else if (strcmp(buff, "End") == 0)
		{
			return;
		}
		else
		{
			std::cout << "Invalid command. \n";
		}
	}
}

Game::Game(unsigned int victoriesOfAlive, unsigned int victoriesOfUndead ,unsigned int money,
	unsigned int capacity, std::ifstream& file):baseOfAlive(money, capacity),baseOfUndead(money,capacity), arena(Arena::getArena(capacity,&baseOfAlive,&baseOfUndead))
{
	if (!file)
	{
		delete arena;
		throw "Error";
	}
	baseOfAlive.setArena(arena);
	baseOfUndead.setArena(arena);

	this->victoriesOfAlive = victoriesOfAlive;
	this->victoriesOfUndead = victoriesOfUndead;

	
		try
		{
			loadNewGame(file);
		}
		catch (...)
		{
			delete arena;
			throw "Error";
		}
		file.close();
}

Game::Game(unsigned int victoriesOfAlive, unsigned int victoriesOfUndead, unsigned int aliveTeamMoney,
	unsigned int undeadTeamMoney, unsigned int capacity,
	std::ifstream& file) :baseOfAlive(aliveTeamMoney, capacity),
	baseOfUndead(undeadTeamMoney, capacity), arena(Arena::getArena(capacity, &baseOfAlive, &baseOfUndead))
{
	if (!file)
	{
		delete arena;
		throw "Error";
	}
	baseOfAlive.setArena(arena);
	baseOfUndead.setArena(arena);

	this->victoriesOfAlive = victoriesOfAlive;
	this->victoriesOfUndead = victoriesOfUndead;

	
		try
		{
			loadSavedGame(file);
		}
		catch (...)
		{
			throw "Error";
		}
		file.close();
}




int Game::checkForWinner(unsigned int& victoriesForUndead,unsigned int& victoriesForAlive) 
{
	if (arena->getCountOfSurvivedAliveUnits() == 0 && arena->getCountOfSurvivedUndeadUnits() != 0)
	{
		std::cout << "Round for the undead units! \n";
		++victoriesForUndead;
		arena->clearUnitsOfTwoArmies();
		if (victoriesOfUndead == 3)
		{
			std::cout << "Winner is undead team!!! \n";
			return -2;
		}
		baseOfAlive.getBonus();
		baseOfUndead.getBonus();
		return -1;
	}
	else if (arena->getCountOfSurvivedUndeadUnits() == 0 && arena->getCountOfSurvivedAliveUnits() != 0)
	{
		++victoriesOfAlive;
		std::cout << "Round for the alive units! \n";
		arena->clearUnitsOfTwoArmies();
		if (victoriesOfAlive == 3)
		{
			std::cout << "Winner is alive team!!! \n";
			return 2;
		}
		baseOfAlive.getBonus();
		baseOfUndead.getBonus();
		return -1;
	}
	return 0;
}

void Game::loadNewGame(std::ifstream& file)
{
	if (file.eof())
	{
		return;
	}
	if (!file)
	{
		throw "Error";
	}

	char buff[64];
	char type[64];
	char name[64];

	file >> buff;
	if (file.eof())
	{
		return;
	}
	if (strcmp(buff, "AliveTeam") == 0)
	{
		while (!file.eof())
		{
			file >> name;
			if (file.eof())
			{
				break;
			}
			if (strcmp(name, "UndeadTeam") == 0)
			{
				break;
			}
			file >> type;
			if (strcmp(type, "UndeadTeam") == 0)
			{
				break;
			}
			if (baseOfUndead.isNameUnique(name) == 1 && baseOfAlive.isNameUnique(name) == 1)
			{
				baseOfAlive.loadCommander(name, type);
				if (baseOfAlive.getUniteByIndex(baseOfAlive.getCountOfUnits() - 1) == nullptr)
				{
					throw "Error";
				}
			}
		}
	}
	else if(strcmp(buff, "UndeadTeam") != 0)
	{
		throw "Error";
	}
	while (!file.eof())
	{
		file >> name;
		if (file.eof())
		{
			break;
		}
		file >> type;
		if (baseOfUndead.isNameUnique(name) == 1 && baseOfAlive.isNameUnique(name) == 1)
		{
			baseOfUndead.loadCommander(name, type);
			if (baseOfUndead.getUniteByIndex(baseOfUndead.getCountOfUnits() - 1) == nullptr)
			{
				throw "Error";
			}
		}
	}
}

void Game::loadSavedGame(std::ifstream& file)
{
	if (!file)
	{
		throw "Error";
	}

	char buff[64];
	char type[64];
	char name[64];

	file >> buff;
	if (strcmp(buff, "AliveTeam") == 0)
	{
		while (!file.eof())
		{
			file >> name;
			if (file.eof())
			{
				break;
			}
			if (strcmp(name, "UndeadTeam") == 0)
			{
				break;
			}
			file >> type;
			if (strcmp(type, "UndeadTeam") == 0 || strcmp(name, "UndeadTeam") == 0)
			{
				break;
			}
			if (baseOfAlive.isNameUnique(name) == 1)
			{
				baseOfAlive.loadCommander(name, type);
				if (baseOfAlive.getUniteByIndex(baseOfAlive.getCountOfUnits() - 1) == nullptr)
				{
					throw "Error";
				}
				try
				{
					baseOfAlive.getUniteByIndex(baseOfAlive.getCountOfUnits() - 1)->readFromFile(file);
				}
				catch (...)
				{
					throw "Error";
				}

			}
		}
	}
	else if (strcmp(buff, "UndeadTeam") != 0)
	{
		throw "Error";
	}
	while (!file.eof())
	{
		file >> name;
		if (file.eof())
		{
			break;
		}
		file >> type;
		if (baseOfUndead.isNameUnique(name) == 1)
		{
			baseOfUndead.loadCommander(name, type);
			if (baseOfAlive.getUniteByIndex(baseOfAlive.getCountOfUnits() - 1) == nullptr)
			{
				throw "Error";
			}
			try
			{
				baseOfUndead.getUniteByIndex(baseOfUndead.getCountOfUnits() - 1)->readFromFile(file);
			}
			catch (...)
			{
				throw "Error";
			}
		}
	}
	baseOfAlive.removeCommanderFromFactory();
	baseOfUndead.removeCommanderFromFactory();
}
