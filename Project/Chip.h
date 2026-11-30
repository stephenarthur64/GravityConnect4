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

class Chip
{
public:
	Chip();
	void Init(Vector2 t_down, Team t_t = Team::None);
	void Update();
	void Draw();
	void SetDownDirection(Vector2 t_down) { downDirection = t_down; }
	void Reset(Vector2 t_down, Team t_t = Team::None);

	void SetPos(Vector2 t_pos);
	static void SetRadius(float t_r) { radius = t_r; }
	static float GetRadius() { return radius; }

	Team GetTeam() const { return team; }
	void SetTeam(Team t_t, bool t_spawnParticles = true);

private:
	Texture2D texture;

	Vector2 position;
	Vector2 downDirection;
	static float radius;
	Team team;

	ParticleSpawner particles;
};

