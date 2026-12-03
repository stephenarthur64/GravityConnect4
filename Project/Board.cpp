#include "Board.h"
#include <map>

/// Constructor for the game board
Board::Board() : rect({0.0f, 0.0f, 0.0f, 0.0f})
{
}

/// Initialises the game board's values
void Board::Init()
{
	texture = LoadTexture("Resources/Board.png");

	directionIndicator = { GetScreenWidth() / 2.0f, GetScreenHeight() - 20.0f };

	float scaleX = GetScreenWidth() * 0.52f / texture.width;
	float scaleY = GetScreenHeight() * 0.6f / texture.height;
	float scale = std::min(scaleX, scaleY);

	rect.width = texture.width * scale;
	rect.height = texture.height * scale;
	rect.x = GetScreenWidth() * 0.5f - rect.width * 0.5f;
	rect.y = GetScreenHeight() * 0.5f - rect.height * 0.5f;

	const Vector2 FIRST_HOLE_POS = { 4.5f, 5.5f };
	const float HOLE_SPACING = 7.0f;

	Chip::SetRadius(2.5f * scale);

	for (int col = 0; col < COL_MAX; col++)
	{
		for (int row = 0; row < ROW_MAX; row++)
		{
			board[col][row].Init(downDirection);

			Vector2 chipPos;
			chipPos.x = rect.x + (FIRST_HOLE_POS.x + col * HOLE_SPACING) * scale;
			chipPos.y = rect.y + (FIRST_HOLE_POS.y + row * HOLE_SPACING) * scale;
			board[col][row].SetPos(chipPos);
		}
	}

	indexDirectionX = -1;
	indexDirectionY = -1;
	rowStart = ROW_MAX - 1;
	colStart = COL_MAX - 1;
	directionIndicator = { GetScreenWidth() / 2.0f, GetScreenHeight() - 20.0f };
}

/// Updates the chips in the game board
void Board::Update()
{
	for (int col = 0; col < COL_MAX; col++)
	{
		for (int row = 0; row < ROW_MAX; row++)
		{
			board[col][row].Update();
		}
	}
}

/// Draws the game board
void Board::Draw()
{
	DrawTexturePro(texture, {0.0f, 0.0f, (float)texture.width, (float)texture.height}, rect, { 0.0f, 0.0f }, 0.0f, WHITE);

	for (int row = 0; row < COL_MAX; row++)
	{
		for (int col = 0; col < ROW_MAX; col++)
		{
			board[row][col].Draw();
		}
	}
}

/// Draws the game board UI
void Board::DrawUi()
{
	switch (currentDirection)
	{
	case Directions::Down:
		DrawText("Down", 10, 10, 20, WHITE);
		break;
	case Directions::Up:
		DrawText("Up", 10, 10, 20, WHITE);
		break;
	case Directions::Left:
		DrawText("Left", 10, 10, 20, WHITE);
		break;
	case Directions::Right:
		DrawText("Right", 10, 10, 20, WHITE);
		break;
	default:
		break;
	}
}

/// Clears the game board, resets all values to default
void Board::ClearBoard()
{
	downDirection = { 0.0f, 1.0f };

	for (int col = 0; col < COL_MAX; col++)
	{
		for (int row = 0; row < ROW_MAX; row++)
		{
			board[col][row].Reset(downDirection);
		}
	}

	indexDirectionX = -1;
	indexDirectionY = -1;
	rowStart = ROW_MAX - 1;
	colStart = COL_MAX - 1;
	directionIndicator = { GetScreenWidth() / 2.0f, GetScreenHeight() - 20.0f };
	currentDirection = Directions::Down;
	directionIndex = 0;
}

/// Checks if the given coordinates are a valid chip placement

/// @param t_x The x coordinate being checked
/// @param t_y The y coordinate being checked
/// @return Whether the given coordinates are valid
bool Board::ValidChipPlacement(int t_x, int t_y)
{
	return (t_y < ROW_MAX && t_y >= 0 && t_x < COL_MAX && t_x >= 0);
}

/// Attempts to place a chip in the game board

/// @param t_slot The slot where the chip is being placed
/// @param t_team The team of the chip being placed
/// @return Whether the chip placement was successful
bool Board::PlaceChip(int t_slot, Team t_team)
{
	bool placed = false;

	int tempX = 0;
	int tempY = 0;

	switch (currentDirection)
	{
	case Directions::Down:
		tempX = t_slot;
		tempY = 0;
		break;
	case Directions::Up:
		tempX = (COL_MAX - 1) - t_slot;
		tempY = ROW_MAX - 1;
		break;
	case Directions::Left:
		tempY = t_slot - 1;
		tempX = COL_MAX - 1;
		break;
	case Directions::Right:
		tempY = (COL_MAX - 1) - t_slot;
		tempX = 0;
		break;
	default:
		break;
	}

	int lastX = tempX; 
	int lastY = tempY;

	while (ValidChipPlacement(tempX, tempY))
	{
		if (board[tempX][tempY].GetTeam() != Team::None)
		{
			if (board[lastX][lastY].GetTeam() == Team::None)
			{
				board[lastX][lastY].SetTeam(t_team);
				placed = true;

				//if (CheckForWin({ (float)lastX, (float)lastY }, t_team))
				//	std::cout << "WIN FOUND: " << static_cast<int>(t_team) << "\n";
			}
			lastX = tempX;
			lastY = tempY;

			tempX += downDirection.x;
			tempY += downDirection.y;

			continue;
		}

		if (!ValidChipPlacement(tempX + downDirection.x, tempY + downDirection.y))
		{
			board[tempX][tempY].SetTeam(t_team);
			placed = true;

			//if (CheckForWin({ (float)tempX, (float)tempY }, t_team))
				//std::cout << "WIN FOUND: " << static_cast<int>(t_team) << "\n";
		}

		lastX = tempX;
		lastY = tempY;

		tempX += downDirection.x;
		tempY += downDirection.y;
	}

	return placed;
}

/// Rotates the game board
void Board::Rotate()
{
	if (!rotating)
	{
		return;
	}

	directionIndex++;

	if (directionIndex >= DIRECTIONS_MAX)
	{
		directionIndex = 0;
	}

	downDirection = allDirections[directionIndex];

	if (downDirection.x == 1)
	{
		currentDirection = Directions::Right;
		indexDirectionX = -1;
		indexDirectionY = -1;
		rowStart = COL_MAX - 1;
		colStart = ROW_MAX - 1;
		directionIndicator = { GetScreenWidth() - 20.0f, GetScreenHeight() / 2.0f };
	}
	if (downDirection.x == -1)
	{
		currentDirection = Directions::Left;
		indexDirectionX = 1;
		indexDirectionY = 1;
		rowStart = 0;
		colStart = 0;
		directionIndicator = { 20.0f, GetScreenHeight() / 2.0f };
	}
	if (downDirection.y == 1)
	{
		currentDirection = Directions::Down;
		indexDirectionX = -1;
		indexDirectionY = -1;
		rowStart = COL_MAX - 1;
		colStart = ROW_MAX - 1;
		directionIndicator = { GetScreenWidth() / 2.0f, GetScreenHeight() - 20.0f };
	}
	if (downDirection.y == -1)
	{
		currentDirection = Directions::Up;
		indexDirectionX = 1;
		indexDirectionY = 1;
		rowStart = 0;
		colStart = 0;
		directionIndicator = { GetScreenWidth() / 2.0f, 20.0f };
	}

	FallChips();

	switch (WholeBoardCheck())
	{
	case Team::Red:
	//	std::cout << "Team with more wins is: Red" << std::endl;
		break;
	case Team::Yellow:
	//	std::cout << "Team with more wins is: Yellow" << std::endl;
		break;
	case Team::Draw:
	//	std::cout << "Draw" << std::endl;
		break;
	default:
		break;
	}
}

/// Checks if the given value is a valid row position

/// @param t_row The column value being checked
/// @return Whether the given value is valid
bool Board::RowLimitCheck(int t_row)
{
	bool result = false;

	switch (currentDirection)
	{
	case Directions::Up:
		result = t_row < COL_MAX;
		break;
	case Directions::Down:
		result = t_row >= 0;
		break;
	case Directions::Left:
		result = t_row < COL_MAX;
		break;
	case Directions::Right:
		result = t_row >= 0;
		break;
	default:
		break;
	}

	return result;
}

/// Checks if the given value is a valid column position

/// @param t_col The column value being checked
/// @return Whether the given value is valid
bool Board::ColLimitCheck(int t_col)
{
	bool result = false;

	switch (currentDirection)
	{
	case Directions::Up:
		result = t_col < ROW_MAX;
		break;
	case Directions::Down:
		result = t_col >= 0;
		break;
	case Directions::Left:
		result = t_col < ROW_MAX;
		break;
	case Directions::Right:
		result = t_col >= 0;
		break;
	default:
		break;
	}

	return result;
}

/// Check this one -------------------------------

/// @param t_dropIndex I dunno
/// @param t_droppedTeam I dunno
/// @return I dunno
bool Board::CheckForWin(Vector2 t_dropIndex, Team t_droppedTeam)
{
	// Error Checking
	if (t_dropIndex.x >= COL_MAX || t_dropIndex.x < 0)
		return false;
	if (t_dropIndex.y >= ROW_MAX || t_dropIndex.y < 0)
		return false;

	// Horizontal Check
	if (CheckHorizontal(t_dropIndex, t_droppedTeam))
		return true;

	// Vertical Check
	if (CheckVertical(t_dropIndex, t_droppedTeam))
		return true;

	// Diagonal Check
	if (CheckDiagonal(t_dropIndex, t_droppedTeam))
		return true;

	return false;
}

/// Check this one -------------------------------

/// @param t_dropIndex I dunno
/// @param t_droppedTeam I dunno
/// @return I dunno
bool Board::CheckHorizontal(Vector2 t_dropIndex, Team t_droppedTeam)
{
	int rowToCheck = t_dropIndex.y;

	int counter = 0;
	for (int x = 0; x < COL_MAX; x++)
	{
		if (board[x][rowToCheck].GetTeam() != t_droppedTeam)
		{
			counter = 0;
			continue;
		}

		counter++;

		if (counter >= WIN_CONDITION)
			return true;
	}

	return false;
}

/// Check this one -------------------------------

/// @param t_dropIndex I dunno
/// @param t_droppedTeam I dunno
/// @return I dunno
bool Board::CheckVertical(Vector2 t_dropIndex, Team t_droppedTeam)
{
	int colToCheck = t_dropIndex.x;

	int counter = 0;
	for (int y = 0; y < ROW_MAX; y++)
	{
		if (board[colToCheck][y].GetTeam() != t_droppedTeam)
		{
			counter = 0;
			continue;
		}

		counter++;

		if (counter >= WIN_CONDITION)
			return true;
	}

	return false;
}


/// Check this one -------------------------------

/// @param t_dropIndex I dunno
/// @param t_droppedTeam I dunno
/// @return I dunno
bool Board::CheckDiagonal(Vector2 t_dropIndex, Team t_droppedTeam)
{
	// Right and left directions
	for (int dir = -1; dir <= 1; dir += 2)
	{
		int counter = 1;

		// Check right
		for (int s = 1; s < WIN_CONDITION; s++)
		{
			int x = t_dropIndex.x + s;
			int y = t_dropIndex.y + s * dir;

			// Bounds check
			if (x < 0 || x >= COL_MAX || y < 0 || y >= ROW_MAX)
				break;

			if (board[x][y].GetTeam() != t_droppedTeam)
				break;

			counter++;
		}

		// Check left
		for (int s = 1; s < WIN_CONDITION; s++)
		{
			int x = t_dropIndex.x - s;
			int y = t_dropIndex.y - s * dir;

			// Bounds check
			if (x < 0 || x >= COL_MAX || y < 0 || y >= ROW_MAX)
				break;

			if (board[x][y].GetTeam() != t_droppedTeam)
				break;

			counter++;
		}

		if (counter >= WIN_CONDITION)
			return true;
	}

	return false;
}

/// Finds the score for horizontal wins on the game board

/// @param t_team The team being scored
/// @return The total score for this team
int Board::GetHorizontalScore(Team t_team)
{
	int totalScore = 0;

	for (int row = 0; row < ROW_MAX; row++)
	{
		for (int col = 0; col <= COL_MAX - WIN_CONDITION; col++)
		{
			int amountOfTeam = 0;
			bool blocked = false;

			for (int i = 0; i < WIN_CONDITION; i++)
			{
				int currentCol = col + i;
				Team currentTeam = board[currentCol][row].GetTeam();

				if (currentTeam != t_team && currentTeam != Team::None)
				{
					blocked = true;
				}
				else if (currentTeam == t_team)
				{
					amountOfTeam++;
				}
			}

			if (!blocked)
			{
				totalScore += GetScoreFromAmount(amountOfTeam);
			}
		}
	}

	return totalScore;
}


/// Finds the score for vertical wins on the game board

/// @param t_team The team being scored
/// @return The total score for this team
int Board::GetVerticalScore(Team t_team)
{
	int totalScore = 0;

	for (int row = 0; row <= ROW_MAX - WIN_CONDITION; row++)
	{
		for (int col = 0; col < COL_MAX; col++)
		{
			int amountOfTeam = 0;
			bool blocked = false;

			for (int i = 0; i < WIN_CONDITION; i++)
			{
				int currentRow = row + i;
				Team currentTeam = board[col][currentRow].GetTeam();

				if (currentTeam != t_team && currentTeam != Team::None)
				{
					blocked = true;
				}
				else if (currentTeam == t_team)
				{
					amountOfTeam++;
				}
			}

			if (!blocked)
			{
				totalScore += GetScoreFromAmount(amountOfTeam);
			}
		}
	}

	return totalScore;
}


/// Finds the score for diagonal wins on the game board

/// @param t_team The team being scored
/// @return The total score for this team
int Board::GetDiagonalScore(Team t_team)
{
	int totalScore = 0;

	// Check both diagonal directions
	for (int dir = -1; dir <= 1; dir += 2)
	{
		for (int col = 0; col < COL_MAX; col++)
		{
			for (int row = 0; row < ROW_MAX; row++)
			{
				// Check if a diagonal fits
				int endX = col + (WIN_CONDITION - 1);
				int endY = row + (WIN_CONDITION - 1) * dir;

				if (!ValidChipPlacement(endX, endY))
					continue;

				int amountOfTeam = 0;
				bool blocked = false;

				// Check each chip in diagonal
				for (int i = 0; i < WIN_CONDITION; i++)
				{
					int x = col + i;
					int y = row + i * dir;

					Team currentTeam = board[x][y].GetTeam();

					// Diagonal Blocked
					if (currentTeam != t_team && currentTeam != Team::None)
					{
						blocked = true;
						break;
					}
					else if (currentTeam == t_team)
					{
						amountOfTeam++;
					}
				}

				if (!blocked)
					totalScore += GetScoreFromAmount(amountOfTeam);
			}
		}
	}

	return totalScore;
}

/// Converts amount of chips in a row to a score

/// @param t_amountOfTeam The amount of chips in a row found for this team
/// @return The resulting score
int Board::GetScoreFromAmount(int t_amountOfTeam)
{
	switch (t_amountOfTeam)
	{
	case 1:
		return SINGLE_ROW_SCORE;
		break;

	case 2:
		return TWO_IN_A_ROW_SCORE;
		break;

	case 3:
		return THREE_IN_A_ROW_SCORE;
		break;

	default: // No score added
		break;
	}

	return 0;
}

/// Checks the entire board for a win state

/// @return The team who won, returns None if there was no win state found
Team Board::WholeBoardCheck()
{
	std::map<Team, int> winCount;
	int totalWins = 0;
	for (int row = 0; row < ROW_MAX; row++)
	{
		for (int col = 0; col < COL_MAX; col++)
		{
			Team teamChecked = board[col][row].GetTeam();
			// Dont count empty slots
			if (teamChecked == Team::None)
				continue;

			if (CheckForWin({ (float)col, (float)row }, teamChecked))
			{
				winCount[teamChecked]++;
				totalWins++;
			}
		}
	}

	// No wins found
	if (totalWins == 0)
		return Team::None;

	// Print what team won
	if (winCount[Team::Red] == winCount[Team::Yellow])
	{
		return Team::Draw;
	}
	else if (winCount[Team::Red] > winCount[Team::Yellow])
	{
		return Team::Red;
	}
	else
	{
		return Team::Yellow;
	}
}

/// Evaluates the current game board for use in MiniMax

/// @param t_team The team being evaluated
/// @return The resulting score for this team
int Board::Evaluate(Team t_team)
{
	Team winningTeam = WholeBoardCheck();

	// A win was found for this team
	if (winningTeam == t_team)
		return 99999; // Win
	
	// A win was found for a different team
	if (winningTeam != t_team && winningTeam != Team::None)
		return -99999; // Lose

	int result = 0;

	if (t_team == Team::Red)
	{
		// Add horizontal score
		result += GetHorizontalScore(Team::Red);
		result -= GetHorizontalScore(Team::Yellow);

		// Add vertical score
		result += GetVerticalScore(Team::Red);
		result -= GetVerticalScore(Team::Yellow);

		// Add diagonal score
		result += GetDiagonalScore(Team::Red);
		result -= GetDiagonalScore(Team::Yellow);
	}
	else if (t_team == Team::Yellow)
	{
		// Add horizontal score
		result += GetHorizontalScore(Team::Yellow);
		result -= GetHorizontalScore(Team::Red);

		// Add vertical score
		result += GetVerticalScore(Team::Yellow);
		result -= GetVerticalScore(Team::Red);

		// Add diagonal score
		result += GetDiagonalScore(Team::Yellow);
		result -= GetDiagonalScore(Team::Red);
	}


	return result;
}

/// Applies a falling force for the chips in the board based on the current direction of gravity
void Board::FallChips()
{
	int tempX = 0;
	int tempY = 0;
	Team teamBuffer;

	for (int row = rowStart; RowLimitCheck(row); row += indexDirectionX)
	{
		for (int col = colStart; ColLimitCheck(col); col += indexDirectionY)
		{
			if (board[row][col].GetTeam() != Team::None)
			{
				tempX = row;
				tempY = col;
				teamBuffer = board[row][col].GetTeam();

				while (ValidChipPlacement(tempX + downDirection.x, tempY + downDirection.y) && board[tempX + (int)downDirection.x][tempY + (int)downDirection.y].GetTeam() == Team::None)
				{
					tempX += downDirection.x;
					tempY += downDirection.y;
				}

				board[row][col].SetTeam(Team::None, false);
				board[tempX][tempY].SetTeam(teamBuffer, false);
			}
		}
	}
}

