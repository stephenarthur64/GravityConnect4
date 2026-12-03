#include "Tree.h"
#include <algorithm>

/// Constructor for the Tree, defaults depth to 0
Tree::Tree() : depth(0)
{
}

/// Builds the search tree

/// @param t_start The initial game board
/// @param t_current The team of the current player
/// @param t_rotate Toggles if the board will process rotation or not
void Tree::BuildTree(Board t_start, Team t_current, bool t_rotate)
{
	ResetTree();

	Team previousPlayer = Team::None;
	if (t_current == Team::Red)
		previousPlayer = Team::Yellow;
	else if (t_current == Team::Yellow)
		previousPlayer = Team::Red;

	startNode.SetBoard(t_start, previousPlayer, 0);
	startNode.SetRotation(t_rotate);
	startNode.GenerateChildren();
	currentNode = std::make_shared<Node>(startNode);
}

/// Resets the current search tree
void Tree::ResetTree()
{
	startNode.ClearChildren();
}

/// Progresses the current root node of the search tree to reflect the current game state

/// @param t_playerMove The move just made by the player
void Tree::IncrementGameState(int t_playerMove)
{
	std::shared_ptr<Node> nextMove = currentNode->FindChildByMove(t_playerMove);
	if (nextMove != nullptr)
	{
		currentNode = nextMove;
	}
	else
	{
		if (currentNode->AddChild(t_playerMove))
		{
			currentNode = currentNode->FindChildByMove(t_playerMove);
		}
		else
		{
			std::cout << "add child failed";
			return;
		}

	}
}

/// Begins the recursive search for the next MiniMax move

/// @param t_depth The maximum depth of the search
/// @param t_team The current team of the MiniMax player
/// @returns The move chosen by MiniMax, between 1 - 7
int Tree::GetMiniMaxMove(int t_depth, Team t_team)
{
	int currentDepth = t_depth;
	int bestMove = -1;
	int bestScore = -9999999;
	int alpha = -9999999;
	int beta = 9999999;

	if (!currentNode->HasChildren())
	{
		currentNode->GenerateChildren();
	}

	std::cout << "Started search for best move" << std::endl;

	for (const std::shared_ptr<Node>& child : currentNode->GetChildren())
	{
		int score = MiniMax(child, currentDepth - 1, false, alpha, beta, t_team);

		if (score > bestScore)
		{
			bestScore = score;
			bestMove = child->GetMove();
		}

		alpha = std::max(alpha, bestScore);
	}

	std::cout << "Best Move is: " << bestMove << std::endl;

	return bestMove;
}


/// Recursive function to run the MiniMax processs

/// @param t_node Current node being expanded
/// @param t_depth The search depth for this run of MiniMax
/// @param t_max Decides whether current node is to be processed as a min or max, True for max and False for min
/// @param t_alpha The alpha value from the parent node
/// @param t_beta The beta value from the parent node
/// @param t_team The current team being processed for a win
/// @returns The heuristic for this node
int Tree::MiniMax(std::shared_ptr<Node> t_node, int t_depth, bool t_max, int t_alpha, int t_beta, Team t_team)
{
	t_node->CalcHeuristic(t_team);
	int heuristic = t_node->GetHeuristic();

	// Stop when win found
	if (t_node->GetWinner() != Team::None)
		return heuristic;

	// Reached max depth
	if (t_depth == 0)
		return heuristic;

	// Create children if not made
	if (!t_node->HasChildren())
	{
		t_node->GenerateChildren();
	}

	const std::vector<std::shared_ptr<Node>>&  t_children = t_node->GetChildren();

	// No valid moves
	if (t_children.empty())
		return 0;

	if (t_max)
	{
		int bestScore = -9999999;

		for (const std::shared_ptr<Node>& child : t_children)
		{
			int score = MiniMax(child, t_depth - 1, false, t_alpha, t_beta, t_team);

			bestScore = std::max(bestScore, score);
			t_alpha = std::max(t_alpha, bestScore);

			// Cutoff
			if (t_alpha >= t_beta)
				break;
		}

		return bestScore;
	}
	else
	{
		int worstScore = 9999999;

		for (const std::shared_ptr<Node>& child : t_children)
		{
			int score = MiniMax(child, t_depth - 1, true, t_alpha, t_beta, t_team);

			worstScore = std::min(worstScore, score);
			t_beta = std::min(t_beta, worstScore);

			if (t_alpha >= t_beta)
				break;
		}

		return worstScore;
	}
}

/// Begins the recursive search through the search tree to find the next Monte-Carlo move

/// @param t_cycles How many times the recursive process will run
/// @param t_depth How deep the search will go
/// @return Returns the move chosen by Monte-Carlo
int Tree::GetMonteCarloMove(int t_cycles, int t_depth)
{
	int move = 0;

	int currentCycles = 0;

	while (currentCycles < t_cycles)
	{
		currentNode->CalculateAllUCT();
		currentNode->SortChildrenByUCT();

		currentNode->visit();
		currentNode->GetFirstChild()->ProcessNodeMonteCarlo(t_depth);

		currentCycles++;
	}

	currentNode->CalculateAllUCT();
	currentNode->SortChildrenByUCT();
	move = currentNode->GetFirstChild()->GetMove();
	std::cout << "Move picked: " << move << "\n";

	return move;
}
