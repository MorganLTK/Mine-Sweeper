#pragma once

// Interface classes for the Model-View-Controller (MVC) architecture used in the game.
class GameModel {
public:
    virtual ~GameModel() = default;
    virtual void update() = 0;
};

class View {
public:
    virtual ~View() = default;

    virtual void draw(GameModel& model) = 0;
};


class Controller {
public:
    virtual ~Controller() = default;

    virtual void handleInput(GameModel& model) = 0;
};

