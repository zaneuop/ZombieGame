#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <thread>

// Class for managing the console with a state machine
class ConsoleManager {
public:
	std::string GiveConsole();
	bool GetConsoleStatus();

	void OutputText(std::string input);

	std::string user;

private:
	bool consoleAvailable;
};

std::string ConsoleManager::GiveConsole()
{
	if (consoleAvailable)
	{
		consoleAvailable = false;

		if (user.empty())
			std::cout << "Input: ";
		else
			std::cout << user << ": ";

		std::string consoleInput;
		std::cin >> consoleInput;

		consoleAvailable = true;

		return consoleInput;
	}
	else
	{
		std::cout << "CONSOLE ERROR!";
		return "";
	}
}

bool ConsoleManager::GetConsoleStatus()
{
	return consoleAvailable;
}

void ConsoleManager::OutputText(std::string input)
{
	consoleAvailable = false;

	for (int i = 0; i < input.length(); ++i)
	{
		std::this_thread::sleep_for(std::chrono::milliseconds(20));
		std::cout << input[i];
	}
	std::cout << '\n';
	consoleAvailable = true;
}

// Zombie defined as a class with a constructor. Instantiated with a unique pointer
class Zombie {
public:
	Zombie(bool strong);

private:
	int health = 0;
	float attackMult = 0;
};

Zombie::Zombie(bool strong)
{
	if (strong)
	{
		health = 120;
		attackMult = 1.25;
	}
	else
	{
		health = 100;
		attackMult = 1;
	}
}

int main()
{
	ConsoleManager _consoleManager;

	_consoleManager.OutputText("What is your name?");
	_consoleManager.user = _consoleManager.GiveConsole();

	// DUMMY
	_consoleManager.OutputText("Zombie attacks your for 10 HP!");
	_consoleManager.GiveConsole();
}