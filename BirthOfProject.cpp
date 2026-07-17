// BirthOfProject.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <ctime>
#include "Zombie.h"
#include "FootSoldier.h"
#include "Game.h"


bool collectInformationForGame(int& goldAliveTeam, int& goldUndeadTeam, unsigned int& capacity, bool& isFileSaved,
	unsigned int& victoriesOfAlive, unsigned int& victoriesOfUndead, std::ifstream& file)
{
	if (!file)
	{
		return 0;
	}

	char buff[64];
	file >> buff;
	if (strcmp(buff, "SAVE") == 0)
	{
		isFileSaved = 1;

		file >> buff;
		if (Unit::checkIsStringIsNumber(buff) == 0)
		{
			goldUndeadTeam = -1;
			std::cout << "Invalid file. \n ";
			return 0;
		}
		else
		{
			goldAliveTeam = std::stoi(buff);
			if (goldAliveTeam < 0)
			{
				return 0;
			}

			file >> buff;
			if (Unit::checkIsStringIsNumber(buff) == 0)
			{
				goldUndeadTeam = -1;
				std::cout << "Invalid file. \n ";
				return 0;
			}
			else
			{
				goldUndeadTeam = std::stoi(buff);
				if (goldUndeadTeam < 0)
				{
					return 0;
				}
			}


			file >> buff;
			if (Unit::checkIsStringIsNumber(buff) == 0)
			{
				goldUndeadTeam = -1;
				std::cout << "Invalid file. \n ";
				return 0;
			}
			else
			{
				capacity = std::stoi(buff);
			}


			file >> buff;
			if (Unit::checkIsStringIsNumber(buff) == 0)
			{
				goldUndeadTeam = -1;
				std::cout << "Invalid file. \n ";
				return 0;
			}
			else
			{
				victoriesOfAlive = std::stoi(buff);
			}
			file >> buff;
			if (Unit::checkIsStringIsNumber(buff) == 0)
			{
				goldUndeadTeam = -1;
				victoriesOfAlive = 0;
				std::cout << "Invalid file. \n ";
				return 0;
			}
			else
			{
				victoriesOfUndead = std::stoi(buff);
			}

			if (victoriesOfAlive >= 3 || victoriesOfUndead >= 3)
			{
				return 0;
			}

			if (!file)
			{
				return 0;
			}
			return 1;
		}
		}
	else if (strcmp(buff, "NEW") == 0)
		{
			isFileSaved = 0;

			file >> buff;
			if (Unit::checkIsStringIsNumber(buff) == 0)
			{
				goldUndeadTeam = -1;
				std::cout << "Invalid file. \n ";
				return 0;
			}
			else
			{
				goldAliveTeam = std::stoi(buff);
				if (goldAliveTeam < 0)
				{
					return 0;
				}
			}


			file >> buff;
			if (Unit::checkIsStringIsNumber(buff) == 0)
			{
				goldUndeadTeam = -1;
				std::cout << "Invalid file. \n ";
				return 0;
			}
			else
			{
				capacity = std::stoi(buff);
			}

			if (!file)
			{
				return 0;
			}
			return 1;

		
	}
		else
		{
			return 0;
		}
}




int main()
{
	srand(time(nullptr));
	unsigned int code = UINT16_MAX;
	 int goldAliveTeam = -1;
	 int goldUndeadTeam = -1;
	unsigned int capacity = 0;
	unsigned int victoriesOfAlive = 0;
	unsigned int victoriesOfUndead = 0;
	bool isFileSaved = 0;
	std::string fileName;
	char buff[64] ;
	while (true)
	{
		std::cout << "Enter command: Exit or Play \n ";
		
			std::cin >> buff;
		
		if (strcmp(buff, "Exit") == 0)
		{
			break;
		}

		else if (strcmp(buff, "Play") == 0)
		{
			std::cout << "Enter file name. \n ";
			try
			{
				std::cin >> fileName;
			}
			catch (...)
			{
				std::cout << "There is problem with game. Clossing..... \n ";
			}
			std::ifstream file(fileName);
			if (!file)
			{
				std::cout << "Invalid file. \n ";
				continue;
			}

			if (collectInformationForGame(goldAliveTeam, goldUndeadTeam, capacity, isFileSaved,
				victoriesOfAlive, victoriesOfUndead, file) == 1)
			{
				if (goldUndeadTeam == -1)
				{
					Game* game = nullptr;
					try
					{
						game = new Game(victoriesOfAlive, victoriesOfUndead, goldAliveTeam, capacity * 2, file);
						game->saveRestartFileOfGame();
						code = game->play();
						delete game;
					}
					catch (...)
					{
						delete game;
						std::cout << "There is problem with game. \n ";
						file.close();
						continue;
					}
					
				}

				else if (goldUndeadTeam > -1)
				{
					Game* game = nullptr;
					try
					{
						game = new Game(victoriesOfAlive, victoriesOfUndead, goldAliveTeam,goldUndeadTeam, capacity * 2, file);
						game->saveRestartFileOfGame();
						code = game->play();
						delete game;

					}
					catch (...)
					{
						delete game;
						std::cout << "There is problem with game. \n ";
						file.close();
						continue;
					}
					
				}

				else
				{
					std::cout << "Invalid file. \n ";
					file.close();
					continue;
				}	
			
			}

			else
			{
				std::cout << "Invalid file. \n ";
				file.close();
				continue;
			}

		}

		else if (strcmp(buff, "Exit") != 0 && strcmp(buff, "Play") != 0)
		{
			std::cout << "Invalid command. \n";
			continue;
		}

		if (code == 0)
		{
			std::ifstream restartFile("RestartFile.txt");
			if (!restartFile)
			{
				std::cout << "There is problem with the game. \n";
				break;
			}
			if (collectInformationForGame(goldAliveTeam, goldUndeadTeam, capacity, isFileSaved, victoriesOfAlive, victoriesOfUndead, restartFile) == 1)
			{
				Game* game = nullptr;
				try
				{
					game = new Game(victoriesOfAlive, victoriesOfUndead, goldAliveTeam, goldUndeadTeam, capacity * 2, restartFile);
					game->saveRestartFileOfGame();
					code = game->play();
					delete game;
				}
				catch (...)
				{
					delete game;
					std::cout << "There is problem with game. \n ";
					restartFile.close();
					continue;
				}
				
			}

		}

		

	}
	
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
