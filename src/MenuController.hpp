#pragma once
#include "Interfaces.hpp"

class GameManager;

class MenuController : public Controller {
public:
	MenuController(GameManager* gameManager) : gameManager{ gameManager } {};

	void handleInput(GameModel& model) override;

private:
	
	GameManager* gameManager;
};