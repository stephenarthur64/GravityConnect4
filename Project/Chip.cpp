#include "Chip.h"

float Chip::radius = 0.0f;

/// Constructor for the chip
Chip::Chip() : team(Team::None), downDirection({0.0f, 0.0f}), position({0.0f, 0.0f})
{
}

/// Initialises the chip's values
void Chip::Init(Vector2 t_down, Team t_t)
{
	texture = LoadTexture("Resources/Chip.png");

	Reset(t_down, t_t);
}

/// Updates the chip's particles
void Chip::Update()
{
	particles.Update();
}

/// Draws the chip to the screen
void Chip::Draw()
{
	Rectangle source = { 0.0f, 0.0f, (float)texture.width, (float)texture.height };
	Rectangle dest = { position.x, position.y, radius * 2.0f, radius * 2.0f };
	Vector2 origin = { radius, radius };
	if (team == Team::Red)
	{
		//DrawCircleV(position, radius, RED);
		DrawTexturePro(texture, source, dest, origin, 0.0f, RED);
	}
	else if (team == Team::Yellow)
	{
		//DrawCircleV(position, radius, YELLOW);
		DrawTexturePro(texture, source, dest, origin, 0.0f, YELLOW);
	}

	particles.Draw();
}

/// Resets the chip to base values

/// @param t_down New direction for down
/// @param t_t Reset team
void Chip::Reset(Vector2 t_down, Team t_t)
{
	downDirection = t_down;
	team = t_t;
}

/// Sets the position of the chip

/// @param t_pos New position for chip
void Chip::SetPos(Vector2 t_pos)
{
	position = t_pos;
	particles.SetValues(position, 360, 360);
}

/// Sets the team for this chip ------------------------------- CHECK

/// @param t_t The team for this chip
/// @param t_spawnParticles Toggles if particles should spawn on this chip ---------------
void Chip::SetTeam(Team t_t, bool t_spawnParticles)
{
	team = t_t;

	if (!t_spawnParticles)
		return;

	particles.ClearColors();

	if (team == Team::Red)
	{
		particles.AddColor(RED);
		particles.CircularSpawn(radius, 1);
	}
	else if (team == Team::Yellow)
	{
		particles.AddColor(YELLOW);
		particles.CircularSpawn(radius, 1);
	}
}
