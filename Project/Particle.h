#pragma once

#include "raylib.h"
#include "stdio.h"
#include <math.h>
#include <memory>
#include <vector>

class Particle
{
public:
    Particle(Vector2 t_pos = { 0.0f, 0.0f }, float t_size = 1.0f, float t_speed = 1.0f, float t_dirAngle = 0.0f, Color t_color = WHITE);
    ~Particle() { active = false; }

    void Move();
    void Draw();

    bool IsActive() const { return active; }

private:
    Vector2 position;
    Vector2 velocity;

    bool active = false;

    float size;
    static const float MIN_SIZE;
    float speed;
    static const int MIN_SPEED = 1;
    float dirAngle;

    Color color;
};