#pragma once
#include "BaseOfAlive.h"
#include "BaseOfUndead.h"
#include "Arena.h"
#include <fstream>

class Game
{
public:
	Game(unsigned int victoriesOfAlive, unsigned int victoriesOfUndead,
		unsigned int money, unsigned int capacity, std::ifstream& file);
	Game(unsigned int victoriesOfAlive, unsigned int victoriesOfUndead,
		unsigned int aliveTeamMoney, unsigned int undeadTeamMoney, unsigned int capacity, std::ifstream& file);
	Game(const Game& other) = delete;
	Game& operator=(const Game& other) = delete;
	~Game();

	unsigned int attackOfAliveTeam();
	void aliveHealingPhase();
	void aliveRevivePhase();

	void attackOfUndeadTeam();
	void undeadHealingPhase();
	void undeadRevivePhase();
	void undeadSpawningPhase();

	void saveGame() const;
	void saveRestartFileOfGame() const;
	unsigned int play();

private:
	BaseOfAlive baseOfAlive;
	BaseOfUndead baseOfUndead;
	Arena* arena ;
	unsigned int victoriesOfAlive;
	unsigned int victoriesOfUndead;

	void loadNewGame(std::ifstream& file);
	void loadSavedGame(std::ifstream& file);
	int checkForWinner(unsigned int& victoriesForUndead, unsigned int& victoriesForAlive);
};

