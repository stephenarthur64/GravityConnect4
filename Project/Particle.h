#pragma once

#include "raylib.h"
#include "stdio.h"
#include <math.h>
#include <memory>
#include <vector>

class Particle
{
public:
    /// Initialising a particle
    Particle(Vector2 t_pos = { 0.0f, 0.0f }, float t_size = 1.0f, float t_speed = 1.0f, float t_dirAngle = 0.0f, Color t_color = WHITE);
    ~Particle() { active = false; }

    void Move();
    void Draw();
    /// returns if the particle is active
    bool IsActive() const { return active; }

private:
    /// Where in the world is the particle
    Vector2 position;
    /// The particles velocity
    Vector2 velocity;

    bool active = false;

    float size;
    /// The particle will no longer be active if their size is less than this
    static const float MIN_SIZE;
    float speed;
    /// The particle will no longer be active if their speed is less than this
    static const int MIN_SPEED = 1;
    /// The direction the particle will move in as a angle
    float dirAngle;

    Color color;
};