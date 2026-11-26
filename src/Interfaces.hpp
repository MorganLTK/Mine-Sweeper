#pragma once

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

