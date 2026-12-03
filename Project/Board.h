#pragma once
#include <raylib.h>
#include <iostream>

#include "Chip.h"

enum class Directions {
	Down,
	Up,
	Left,
	Right
};

/// The game board with every active chip that processes win / loss, chip movement and chip placement
class Board
{
public:
	Board();
	void Init();
	void Update();
	void Draw();
	void DrawUi();

	void ClearBoard();

	bool ValidChipPlacement(int t_x, int t_y);
	bool RowLimitCheck(int t_row);
	bool ColLimitCheck(int t_col);

	bool PlaceChip(int t_slot, Team t_team);
	void Rotate();
	void FallChips();

	/// Gets the current direction of gravity

	/// @return The current down direction
	Directions GetDirection() const { return currentDirection; }
	Team WholeBoardCheck();

	/// Toggles if the game board is rotating
	void ToggleRotating() { rotating = !rotating; }

	int Evaluate(Team t_team);
	/// The current direction of gravity
	Directions currentDirection = Directions::Down;

	/// Gets the dimensions of the game board's visuals

	/// @return The rect of the game board
	Rectangle GetRect() const { return rect; }

private:
	/// The board's texture
	Texture2D texture;

	bool CheckForWin(Vector2 t_dropIndex, Team t_droppedTeam);
	// Specific win types
	bool CheckHorizontal(Vector2 t_dropIndex, Team t_droppedTeam);
	bool CheckVertical(Vector2 t_dropIndex, Team t_droppedTeam);
	bool CheckDiagonal(Vector2 t_dropIndex, Team t_droppedTeam);

	// Count horizontals
	/// CHECK THIS ONE -----------------------
	static const int SINGLE_ROW_SCORE = 10;
	/// CHECK THIS ONE -----------------------
	static const int TWO_IN_A_ROW_SCORE = 50;
	/// CHECK THIS ONE -----------------------
	static const int THREE_IN_A_ROW_SCORE = 150;
	int GetHorizontalScore(Team t_team);
	int GetVerticalScore(Team t_team);
	int GetDiagonalScore(Team t_team);
	int GetScoreFromAmount(int t_amountOfTeam);

	/// The max amount of columns in the game board
	static const int COL_MAX = 7;
	/// The max amount of rows in the game board
	static const int ROW_MAX = 6;
	/// The current game board
	Chip board[COL_MAX][ROW_MAX];
	/// What turn the rotation will happen on
	static const int ROTATE_TURN = 4;
	/// The vector for the direction of gravity
	Vector2 downDirection = { 0.0f, 1.0f };
	/// The index for which direction is currently selected
	int directionIndex = 0;
	/// The maximum number of possible directions
	static const int DIRECTIONS_MAX = 4;
	/// An array of all Vector2s for each direction of gravity
	Vector2 allDirections[DIRECTIONS_MAX] = { {0.0f, 1.0f}, {1.0f, 0.0f}, {0.0f, -1.0f}, {-1.0f, 0.0f} };

	/// The starting row for a loop
	int rowStart = 0;
	/// The starting column for a loop
	int colStart = 0;
	/// The direction of X in a loop
	int indexDirectionX = 1;
	/// The direction of Y in a loop
	int indexDirectionY = 1;

	/// The amount of chips that constitutes a win
	static const int WIN_CONDITION = 4;

	/// CHECK THIS ONE ------------
	Rectangle rect;

	/// Whether the board is currently rotating
	bool rotating = true;
};

