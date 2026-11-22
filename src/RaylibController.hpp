#pragma once
#include "Interfaces.hpp"

 class RaylibController : public Controller {
 public:
   
    void handleInput(BoardModel& model) override;
 };
    