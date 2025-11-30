#ifndef CREATURE
#define CREATURE

#include <iostream>
#include "Random.h"
#include <string_view>

class Creature
{
public:
	Creature()													//Default constr
	{}
	Creature (std::string_view name, char symbol,				//Constr
			  int health, int damage, int gold)
		: m_name    { name   }
		, m_symbol  { symbol }
		, m_health  { health }
		, m_damage 	{ damage }
		, m_gold    { gold   }
	{}

	std::string_view name()   { return m_name;   }				//Getters
	char			 symbol() { return m_symbol; }
	int				 health() { return m_health; }
	int 			 damage() { return m_damage; }
	int				 gold()   { return m_gold;   }

	void reduceHealth(int dmg)
	{
		m_health -= dmg;
	}

	bool isDead()
	{
		return m_health <= 0;
	}

	void addGold(int gold)
	{
		m_gold += gold;
	}
protected:
	std::string& setName()   { return m_name;   }				//Setters
	char& 		 setSymbol() { return m_symbol; }
	int& 		 setHealth() { return m_health; }
	int& 		 setDamage() { return m_damage; }
	int& 		 setGold()   { return m_gold;   }
private:
	std::string m_name     {};									//Vars
	char        m_symbol   {};
	int 		m_health   {};
	int			m_damage   {};
	int			m_gold	   {};
};



class Player : public Creature
{
public:
	Player (std::string_view name)
		: Creature (name, '@', 10, 1, 0)						//Name, symbol, health, dmg, gold
	{}

	int level() { return m_level; }								//Getter

	void levelUp()												//Levelsup
	{
		++m_level;
		++setDamage();
		std::cout << "You are now level " << m_level << ".\n";
	}

	bool hasWon()												//Win
	{
		return m_level >= 20;
	}
private:
	int m_level { 1 };
};


class Monster : public Creature
{
public:
	enum Type
	{
		dragon,
		orc,
		slime,
		maxTypes
	};

	Monster (Type type)
		: m_type { type }
	{
		switch (type)
		{
		case dragon:
			setName()   = "dragon";
			setSymbol() = 'D';
			setHealth() = 20;
			setDamage() = 4;
			setGold()   = 100;
			break;
		case orc:
			setName()   = "orc";
			setSymbol() = 'o';
			setHealth() = 4;
			setDamage() = 2;
			setGold()   = 25;
			break;
		case slime:
			setName()   = "slime";
			setSymbol() = 's';
			setHealth() = 1;
			setDamage() = 1;
			setGold()   = 10;
			break;
		case maxTypes:
			break;
		default:
			break;
		}
	}

	static Monster getRandomMonster()
	{
		return Monster { static_cast<Type>(Random::get(0, maxTypes - 1)) };
	}
private:
	[[maybe_unused]] Type m_type {};
};

#endif
