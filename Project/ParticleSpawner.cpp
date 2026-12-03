#include "ParticleSpawner.h"

/// Set the values of this particle spawner
void ParticleSpawner::SetValues(Vector2 t_pos, int t_angleLeeway, float t_dirAngle)
{
    position = t_pos;
    angleLeeway = t_angleLeeway;
    dirAngle = t_dirAngle;
}


/// Add a color to the possible colors that could be used for a particle
void ParticleSpawner::AddColor(Color t_color)
{
    colors.push_back(t_color);
}

/// Spawn the MAX_PARTICLE amount, each with random speed, size, direction and color
void ParticleSpawner::Spawn()
{
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        float randDir = RandomizeDir();
        int randSpeed = (rand() % 5) + 5;
        int randSize = (rand() % 7) + 7;
        Color randColor = RandomizeColor();

        particles.push_back(Particle(position, randSize, randSpeed, randDir, randColor));
    }

    active = true;
}

/// Spawn particles at the position of this object, each with random speed, size, direction and color

/// @param t_amount The amount of times spawn would be called
void ParticleSpawner::Spawn(int t_amount)
{
    for (int iteration = 0; iteration < t_amount; iteration++)
    {
        for (int i = 0; i < MAX_PARTICLES; i++)
        {
            float randDir = RandomizeDir();
            int randSpeed = (rand() % 5) + 5;
            int randSize = (rand() % 7) + 7;
            Color randColor = RandomizeColor();

            particles.push_back(Particle(position, randSize, randSpeed, randDir, randColor));
        }
    }
    active = true;
}

/// Spawn particles on the edge of a circle centered at the position with t_radius radius, each with random speed, size, direction and color

/// @param t_amount The amount of times spawn would be called
/// @param t_radius The radius of the circle being used for the edge spawn position
void ParticleSpawner::CircularSpawn(int t_amount, float t_radius)
{
    for (int iteration = 0; iteration < t_amount; iteration++)
    {
        for (int i = 0; i < MAX_PARTICLES; i++)
        {
            float randDir = RandomizeDir();
            Vector2 randPos = PosOnCircle(randDir, t_radius);
            int randSpeed = (rand() % 5) + 5;
            int randSize = (rand() % 7) + 7;
            Color randColor = RandomizeColor();

            particles.push_back(Particle(randPos, randSize, randSpeed, randDir, randColor));
        }
    }

    active = true;
}

/// Check if any particles are still active
bool ParticleSpawner::CheckIfParticalsActive()
{
    for (Particle& p : particles)
    {
        if (p.IsActive())
        {
            return false; // At least one particle  is active
        }
    }

    // No particles are active
    return true;
}

/// Update all active particles
void ParticleSpawner::Update()
{
    if (CheckIfParticalsActive())
    {
        particles.clear();
        active = false;
    }

    if (active && !paused)
    {
        for (Particle& p : particles)
        {
            if (p.IsActive())
            {
                p.Move();
            }
        }
    }
    else if (paused)
    {
        printf("Particles are paused");
    }
}

/// Draw all active particles
void ParticleSpawner::Draw()
{
    for (Particle& p : particles)
    {
        if (p.IsActive())
        {
            p.Draw();
        }
    }
}

/// Get a position along the circumference of a circle
Vector2 ParticleSpawner::PosOnCircle(float t_angle, float t_radius)
{
    Vector2 randPos = { 0.0f, 0.0f };
    float randAngle = rand() % 360;
    t_angle = t_angle * DEG2RAD;

    randPos.x = position.x + t_radius * cos(t_angle);
    randPos.y = position.y + t_radius * sin(t_angle);


    return randPos;
}

/// Get a random direction within the angleLeeway restriction
float ParticleSpawner::RandomizeDir()
{
    // Randomize direction
    float result = 0.0f;
    float randLeewat = rand() % angleLeeway;
    if (rand() % 2 == 0)
    {
        result = dirAngle + randLeewat;
    }
    else
    {
        result = dirAngle - randLeewat;
    }

    return result;
}

/// Get a random color from the possible colors
Color ParticleSpawner::RandomizeColor()
{
    if (colors.size() <= 0)
        return WHITE;

    return colors[rand() % colors.size()];;
}