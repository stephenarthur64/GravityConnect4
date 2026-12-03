#include "Node.h"
#include <algorithm>

static float explorationConstant = 1.41f;

/// The constructor for Node
Node::Node()
{
}

/// Assigns the board for this node

/// @param t_board The current board
/// @param t_team The team for this node
/// @param t_turn The current overall game turn
void Node::SetBoard(Board t_board, Team t_team, int t_turn)
{
	board = t_board;

	currentPlayer = t_team;
	if (t_turn == 0)
	{
		rootTeam = t_team;
	}
	currentTurn = t_turn;
}

/// Generates a full 7 children for all 7 total moves
void Node::GenerateChildren()
{
	for (int i = 0; i < 7; i++)
	{
		AddChild(i);
	}
}

/// Attempts to create a child node

/// @param t_move The move that the new child will be using
/// @return Whether the child was sucessfully created
bool Node::AddChild(int t_move)
{
	Team nextTeam = Team::None;

	if (currentPlayer == Team::Red)
	{
		nextTeam = Team::Yellow;
	}
	else if (currentPlayer == Team::Yellow)
	{
		nextTeam = Team::Red;
	}
	else
	{
		std::cout << "ERROR - No team assigned\n";
		return false;
	}

	std::shared_ptr<Node> child = std::make_shared<Node>();

	child->SetBoard(board, nextTeam, currentTurn + 1);
	child->SetRotation(rotating);
	if (child->board.PlaceChip(t_move, nextTeam))
	{
		if (child->currentTurn % 4 == 0 && rotating)
		{
			child->board.Rotate();
		}
		child->parent = this;
		child->moveUsed = t_move;
		child->rootTeam = rootTeam;
		children.push_back(child);
		return true;
	}
	return false;
}


/// Finds the first child in children that has used the given move

/// @param t_move The move being searched for, between 1 - 7
std::shared_ptr<Node> Node::FindChildByMove(int t_move)
{
	if (children.size() == 0)
	{
		return nullptr;
	}

	for (std::shared_ptr<Node> n : children)
	{
		if (n->moveUsed == t_move)
		{
			return n;
		}
	}

	return nullptr;
}

/// Calculates the Heuristic of this node

/// @param t_team The team whose win state will be processed
void Node::CalcHeuristic(Team t_team)
{
	heuristic = board.Evaluate(t_team);
}

/// Calculates the UCT of this node
void Node::CalculateUCT()
{
	float exploitation = 0.0f;
	float exploration = 0.0f;

	if (parent != nullptr)
	{
		if (visits > 0 && parent->visits > 0)
		{
			exploitation = (double)wins / visits;
			exploration = sqrt((log((double)parent->visits) / visits));
		}

		UCT = exploitation + (explorationConstant * exploration);
	}
}

/// Calculates the UCT of this node and all of its children
void Node::CalculateAllUCT()
{
	CalculateUCT();

	for (std::shared_ptr<Node> n : children)
	{
		n->CalculateUCT();
	}
}

/// Sorts the children of this node by their UCT, from highest to lowest
void Node::SortChildrenByUCT()
{
	if (children.size() == 0) { return; }
	std::sort(children.begin(), children.end(),
		[](std::shared_ptr<Node> const Node1, std::shared_ptr<Node> const Node2)
		{
			return Node1->UCT > Node2->UCT;
		});
}

/// Processes the node for the Monte-Carlo algorithm

/// @param t_depth The total depth the search can go
void Node::ProcessNodeMonteCarlo(int t_depth)
{
	int simulationResult = SimulationMonteCarlo(rootTeam, t_depth - 1); // 0 for loss / draw, 1 for win
	visits++;
	wins += simulationResult;
}

/// Recursively runs the simulations for Monte-Carlo

/// @param t_originalTeam The original team of the node initially being process by Monte-Carlo, used to ensure the correct team is being checked for a win
/// @param t_depth The current depth of the search
/// @return Whether the terminal node was a win, loss or draw. A win = 1 while a loss/draw = 0
int Node::SimulationMonteCarlo(Team t_originalTeam, int t_depth)
{
	int result = 0;
	int nextMove = 0;
	bool childMade = false;
	int allMoves = 0;

	if (t_depth <= 0)
	{
		return 0;
	}

	visits++;


	Team winState = board.WholeBoardCheck();

	if (winState == Team::None) // Not terminal node
	{
		FindAllPossibleMoves();

		for (int i = 0; i < 7; i++) // Check if there are any possible moves
		{
			if (possibleMoves[i] == 1)
			{
				allMoves++;
			}
		}

		if (allMoves == 0)
		{
			return 0; // Draw
		}

		while (!childMade)
		{
			nextMove = rand() % 7;
			std::shared_ptr<Node> nextChild = FindChildByMove(nextMove);
			
			if (nextChild != nullptr) // if child node already exists
			{
				result = nextChild->SimulationMonteCarlo(t_originalTeam, t_depth - 1);
				childMade = true;
			}
			else if (possibleMoves[nextMove] == 1)
			{
				childMade = AddChild(nextMove);
				result = children.back()->SimulationMonteCarlo(t_originalTeam, t_depth - 1);
			}
		}
	}
	else if (winState == t_originalTeam) // Win
	{
		result = 1;
	}
	else // Lose
	{
		result = 0;
	}

	// Increments for terminal node and back propagation
	if (result == 1)
	{
		wins++;
	}

	return result;

}

/// Finds all possible moves for the current board state and assigns them to possibleMoves

void Node::FindAllPossibleMoves()
{
	Board dummy = board;

	for (int i = 0; i < 7; i++)
	{
		if (dummy.PlaceChip(i, currentPlayer))
		{
			possibleMoves[i] = 1;
		}
		else
		{
			possibleMoves[i] = 0;
		}
		dummy = board;
	}
}

