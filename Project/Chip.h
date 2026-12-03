#pragma once
#include <raylib.h>
#include <raymath.h>

#include "ParticleSpawner.h"

enum class Team {
	None = -1,
	Red,
	Yellow,
	Draw
};

/// The individual chips in the game board
class Chip
{
public:
	Chip();
	void Init(Vector2 t_down, Team t_t = Team::None);
	void Update();
	void Draw();
	/// Sets the current down direction of gravity

	/// @param t_down The direction to be set to down
	void SetDownDirection(Vector2 t_down) { downDirection = t_down; }
	void Reset(Vector2 t_down, Team t_t = Team::None);

	void SetPos(Vector2 t_pos);
	/// Sets the curret radius of all chips

	/// @param t_r The new radius for chips
	static void SetRadius(float t_r) { radius = t_r; }
	/// Gets the radius for all chips

	/// @return The value for the radius
	static float GetRadius() { return radius; }

	/// Gets the current team for this chip

	/// @return The chip's team
	Team GetTeam() const { return team; }
	void SetTeam(Team t_t, bool t_spawnParticles = true);

private:
	/// The texture for this chip
	Texture2D texture;

	/// The position of this chip
	Vector2 position;
	/// The current down direction
	Vector2 downDirection;
	/// The radius of all chips
	static float radius;
	/// The team for this chip
	Team team;

	/// An instance of a particle spawner
	ParticleSpawner particles;
};

