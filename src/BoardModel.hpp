#pragma once
#include "Interfaces.hpp"


//Struct for each cell on the board, containing its state, whether it is a mine, and whether it is hidden.
struct Cell {
	// The state of the cell, which can be NONE, UNSURE, or FLAGGED.
	enum class State { NONE, UNSURE, FLAGGED };
	State state;

	// Whether the cell is a mine or not.
	bool isMine;

	// Whether the cell is hidden or revealed.
	bool isHidden;


	//Constructor for the Cell struct, initializing its state, mine status, and hidden status.
	Cell(bool isHidden = true, bool isMine = false, State state = State::NONE) :  isMine{ isMine }, isHidden{ isHidden }, state { state } {}
};

class BoardModel : public GameModel {
public:

	// The dimensions of the board (width and height) and the maximum allowed dimensions.
	static int boardHeight;
	static int boardWidth;
	static const int MAX_BOARD_WIDTH = 32;
	static const int MAX_BOARD_HEIGHT = 32;
	static const int BOARD_SIZE = MAX_BOARD_WIDTH * MAX_BOARD_HEIGHT;


	// The number of left clicks, right clicks, and the elapsed time since the game started.
	int leftClicks = 0;
	int rightClicks = 0;
	float elapsedTime = 0.0f;

	
	int totalMines;
				
	// Debug mode flag. When true, the game will reveal all mines for testing purposes.
	bool debugMode = false;


	// The current state of the game (playing, won, lost, or paused)
	enum class GameState { PLAYING, WON, LOST, PAUSED };
	GameState gameState;

	// The difficulty level of the game (easy, medium, or hard)
	enum class Difficulty {EASY, MEDIUM, HARD};
	Difficulty difficulty;

	
	//Override the update method from GameModel to update the elapsed time.
	void update() override;

	// Initializes the board, creating a grid of cells with no mines and all cells hidden.
	void initializeBoard();

	// Picks random spots on the board to place mines.
	void generateRandomMines();

	// Starts a new game by initializing the board, resetting click counts and elapsed time, and setting the first click flag.
	void startGame();

	// Checks all cells to see if they are hidden or flagged correctly and returns the result.
	bool isWinConditionMet() const;

	// Sets state of the game to lost and marks all wrongly flagged cells as unsure.
	void onGameLost();

	// Sets state of the game to won and flags all mines.
	void onGameWon();

	// Calls isWinConditionMet() and sets the game state to won if the condition is met.
	void checkForWinCondition();


	//Sets the difficulty level of the game and adjusts the board dimensions and total mines accordingly.
	void setDifficulty(Difficulty difficulty);

	// Reveals the cell at the specified coordinates, and if it's the first click, generates mines and ensures the clicked cell is not a mine.
	void revealCellAt(int x, int y);


	// Sets state of all mine cells to FLAGGED
	void flagAllMines();

	// Sets state of all cells with FLAGGED that are not on mines to UNSURE
	void markAllWrongFlags();

	// Returns the number of mines adjacent to the cell at the specified coordinates.
	int nearbyMinesCount(int x, int y);

	// If number of flags around specified coordinates is equal to the number of mines around it, reveal all hidden cells around it.
	void chordCellAt(int x, int y);

	// Returns the total number of mines minus the number of flagged cells on the board.
	int minesRemaining() const;

	// Returns the number of hidden cells on the board.
	int hiddenCount() const;

	// Gets cell at specified coordinates.
	Cell getCellAt(int x, int y) { return BoardModel::board[x][y]; }

	//Sets the state of the cell at the specified coordinates.
	void setCellState(int x, int y, Cell::State state) { board[x][y].state = state; }

	//Sets the hidden state of the cell at the specified coordinates.
	void setCellHidden(int x, int y, bool isHidden) { board[x][y].isHidden = isHidden; }

private:

	// Returns the number of flagged cells adjacent to the cell at the specified coordinates.
	int nearbyFlagsCount(int x, int y) const;

	// The board is represented as a 2D array of Cell objects.
	static Cell board[MAX_BOARD_WIDTH][MAX_BOARD_HEIGHT];

	// Returns true if the specified coordinates are within the bounds of the board.
	bool isPointValid(int x, int y) const { return x >= 0 && x < BoardModel::boardHeight && y >= 0 && y < BoardModel::boardWidth; }

	// Makes sure that first click is never a mine by generating mines after the first click and ensuring that the clicked cell is not a mine.
	void onFirstClick(int x, int y);

	// Flag to indicate whether the first click has occurred. 
	bool isFirstClick;

	
};
