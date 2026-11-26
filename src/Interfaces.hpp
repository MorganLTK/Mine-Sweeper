#pragma once
#include "BoardModel.hpp"

class View {
public:
    virtual ~View() = default;

    virtual void draw(const BoardModel& model) = 0;
};


class Controller {
public:
    virtual ~Controller() = default;

    virtual void handleInput(BoardModel& model) = 0;
};

/*class Model {
public:
	virtual ~Model() = default;
	virtual void update() = 0;
};*/