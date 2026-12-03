#pragma once
#include "Node.h"
#include <memory>

/// The search tree that processes the MiniMax and Monte-Carlo algorithms
class Tree
{
public:
	Tree();
	void BuildTree(Board t_start, Team t_current, bool t_rotate);
	void ResetTree();
	void IncrementGameState(int t_playerMove);

	// Minimax
	int GetMiniMaxMove(int t_depth, Team t_team);
	int MiniMax(std::shared_ptr<Node> t_node, int t_depth, bool t_max, int t_alpha, int t_beta, Team t_team);

	int GetMonteCarloMove(int t_cycles, int t_depth);

private:
	/// The initial root node for the tree
	Node startNode;
	/// The current node at the head of the tree
	std::shared_ptr<Node> currentNode;
	/// The depth of the tree
	int depth;
};

