#include "Creature.h"
#include "Random.h"
#include <cstdlib>
#include <iostream>

//Making functions inline to prevent -Werror with -Weverything
inline void attackPlayer(Player& player, Monster& monster)
{
	std::cout << "The " << monster.name() << " hit your for " << monster.damage() << '\n';
	player.reduceHealth(monster.damage());
}


inline void attackMonster(Player& player, Monster& monster)
{
	std::cout << "You hit the " << monster.name() << " for " << player.damage() << '\n';
	monster.reduceHealth(player.damage());
}


inline void killedMonster(Player& player, Monster& monster)
{
	std::cout << "You killed the " << monster.name() << '\n';
	player.levelUp();
	std::cout << "You found " << monster.gold() << " gold" << '\n';
	player.addGold(monster.gold());
}


inline void killedPlayer(Player& player)
{
	std::cout << "You died at level " << player.level();
	std::cout << " and with " << player.gold() << " gold.\n";
	std::cout << "Too bad you can't take it with you!";
}


inline void fightMonster(Player& player)
{
	Monster monster { Monster::getRandomMonster() };
	std::cout << "You have encountered a " << monster.name();
	std::cout << " (" << monster.symbol() << ")\n";




	while (true)												//Keep looping as long as they don't escape
	{
		
		std::cout << "(R)un or (F)ight: ";
		bool escaped { static_cast<bool>(Random::get(0, 1)) };
		char usrIn {};
		std::cin  >> usrIn;

		if (usrIn == 'F')
		{
			attackMonster(player, monster);
			if (monster.isDead())
			{
				killedMonster(player, monster);
				return;
			}
			attackPlayer(player, monster);
			if (player.isDead())
			{
				killedPlayer(player);
				return;
			}
		}
		else
		{
			if (escaped)
			{
				std::cout << "You successfully fled\n";
				return;
			}
			
			std::cout << "You failed to flee\n";
			attackPlayer(player, monster);
			if (player.isDead())
			{
				killedPlayer(player);
				return;
			}
			attackMonster(player, monster);
			if (monster.isDead())
			{
				killedMonster(player, monster);
				return;
			}
		}
	}
}


int main()
{
	std::cout << "What is your player name: ";						//Prompt for playse
	std::string name {};											//Get name
	std::cin >> name;
	std::cout << "Welcome " << name << '\n';

	Player player { name };											//Create player
	
	while ((!player.hasWon()) && (!player.isDead()))
	{
		fightMonster(player);
	}

	if (player.hasWon())
		std::cout << "You won now retire";

	return EXIT_SUCCESS;
}
