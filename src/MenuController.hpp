#pragma once
#include "Interfaces.hpp"

class GameManager;

// Controller class for handling input in the menu screens of the game.
class MenuController : public Controller {
public:
	MenuController(GameManager* gameManager) : gameManager{ gameManager } {};

	void handleInput(GameModel& model) override;

private:
	
	GameManager* gameManager;
};