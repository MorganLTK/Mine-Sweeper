#pragma once
#include "raylib.h"
#include "Interfaces.hpp"
#include "BoardModel.hpp"

 class BoardController : public Controller {
 public:
   
    void handleInput(GameModel& model) override;
 };
    