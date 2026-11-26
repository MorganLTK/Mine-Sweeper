#pragma once
#include "Interfaces.hpp"

class GameManager;

class MenuController : public Controller {
public:
	MenuController(GameManager* gameManager) : gameManager{ gameManager } {};

	void handleInput(GameModel& model) override;


	//void handleButtonClicks(MenuModel* menuModel, GameManager* gameManager);

private:
	
	GameManager* gameManager;
};