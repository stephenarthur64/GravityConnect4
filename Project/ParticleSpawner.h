#pragma once

#include "Particle.h"

class ParticleSpawner
{
public:
    void SetValues(Vector2 t_pos, int t_angleLeeway, float t_dirAngle);

    void ClearColors() { colors.clear(); }
    void AddColor(Color t_color);

    void Spawn();
    void Spawn(int t_amount);
    void CircularSpawn(int t_amount, float t_radius);

    void Update();
    void Draw();

    bool CheckIfParticalsActive();
private:
    // Randomizing functions
    float RandomizeDir();
    Color RandomizeColor();
    Vector2 PosOnCircle(float t_angle, float t_radius);

    /// The position that particles will be spawned at
    Vector2 position;

    static const int MAX_PARTICLES = 5;
    std::vector<Particle> particles;

    /// The restriction on the angle that the particles will come out at
    int angleLeeway;
    /// The direction the particles will shoot out
    float dirAngle;

    /// Every color a particle could be
    std::vector<Color> colors;

    bool paused = false;
    bool active = false;
};
