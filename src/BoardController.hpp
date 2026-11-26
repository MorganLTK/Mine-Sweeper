#pragma once
#include "Interfaces.hpp"

class BoardController : public Controller {
public:
	BoardController() = default;
   
    void handleInput(GameModel& model) override;
};
    