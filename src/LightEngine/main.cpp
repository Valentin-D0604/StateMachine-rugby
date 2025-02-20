
#include <SFML/Graphics.hpp>
#include <iostream>

#include "GameManager.h"
#include "RugbyScene.h"

#include <cstdlib>
#include <crtdbg.h>

int main() 
{
	srand(time(NULL));
    GameManager* pInstance = GameManager::Get();

	pInstance->CreateWindow(1280, 720, "RugbyScene", 60, sf::Color::Black);

	pInstance->LaunchScene<RugbyScene>();
	


	return 0;
}