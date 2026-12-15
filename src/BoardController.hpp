#pragma once
#include "Interfaces.hpp"

// Controller class for handling input in the board screen of the game.
class BoardController : public Controller {
public:
	BoardController() = default;
   
    void handleInput(GameModel& model) override;
};
    