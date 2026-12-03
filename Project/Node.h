#pragma once
#include <memory>
#include <vector>
#include "Board.h"

/// The nodes in the search tree that process calculations for MiniMax and Monte-Carlo
class Node
{
public:
	Node();
	void SetBoard(Board t_board, Team t_team, int t_turn);
	void GenerateChildren();
	bool AddChild(int t_move);
	/// Sets the heuristic for this node
	void SetHeuristic(float t_h) { heuristic = t_h; }
	/// Clears the node's children
	void ClearChildren() { children.clear(); }

	/// Toggles if this node will process rotation on its game board
	void SetRotation(bool t_rotate) { rotating = t_rotate; }

	/// Checks if this node has children

	/// @return If the node has children
	bool HasChildren() const { return !children.empty(); }
	/// Gets the node's children

	/// @return The node's vector of children
	const std::vector<std::shared_ptr<Node>>& GetChildren() const { return children; }

	// MiniMax
	void CalcHeuristic(Team t_team);
	/// Gets the heuristic for this node
	int GetHeuristic() const { return heuristic; }
	/// Checks if the node's current game board has a winner
	Team GetWinner() { return board.WholeBoardCheck(); }

	std::shared_ptr<Node> FindChildByMove(int t_move);
	
	// Monte-Carlo
	void CalculateUCT();
	void CalculateAllUCT();
	void SortChildrenByUCT();
	void ProcessNodeMonteCarlo(int t_depth);
	int SimulationMonteCarlo(Team t_originalTeam, int t_depth);
	void FindAllPossibleMoves();
	/// Visits a node, generates children if it has none
	void visit() { visits++; if (children.size() == 0) { GenerateChildren(); } }

	/// Gets the first child in the children vector

	/// @return First child node
	std::shared_ptr<Node> GetFirstChild() { return children.front(); }
	/// Gets the move this node used

	/// @return The move used by the node
	int GetMove() const { return moveUsed; }

private:
	/// The move the node used
	int moveUsed = 0;
	/// The current turn of the game board in the node
	int currentTurn = 0;
	/// The children to this node
	std::vector<std::shared_ptr<Node>> children;
	/// The nodes parent
	Node* parent = nullptr;
	/// The current game board
	Board board;
	/// The team for this node
	Team currentPlayer = Team::None;
	/// The original team of the node that created this one
	Team rootTeam = Team::None;
	/// The heuristic of this node
	float heuristic = 0.0f;
	/// How many wins were found from this node
	int wins = 0;
	/// How many times this node has been visited
	int visits = 0;
	/// The current UCT of this node
	float UCT = INFINITY;
	/// An array of possible moves from this node's game board
	int possibleMoves[7] = {};
	/// Toggle for if this node is processing the game board's rotation
	bool rotating = true;
};

