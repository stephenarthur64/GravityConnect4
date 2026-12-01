#pragma once
#include <raygui.h>
#include "Tree.h"
#include <map>
#include <thread>

enum class GameStates
{
    PreGame,
    Game,
    PostGame
};
enum class Difficulties
{
    Easy,
    Medium,
    Hard
};

enum class PlayerType
{
    Player,
    MiniMax,
    MonteCarlo
};

class Game
{
public:
    void Init();
    void Draw();
    void Update();

private:

    // AI Thread
    std::thread aiThread;
    void UpdateAi();
    void AiTurn();
    std::atomic<bool> aiFinished = false;
    bool aiThinking = false;
    int aiMove;

    Difficulties difficultyP1 = Difficulties::Easy;
    Difficulties difficultyP2 = Difficulties::Easy;

    void DrawPreGame();
    void UpdatePreGame();
    bool dropdownEditMode1 = false;
    bool difficultyDropdownEditMode1 = false;
    bool dropdownEditMode2 = false;
    bool difficultyDropdownEditMode2 = false;
    int player1TypeChosenInt = 0;
    int player1DifficultyChosenInt = 0;
    int player2TypeChosenInt = 0;
    int player2DifficultyChosenInt = 0;
    float spacing;
    PlayerType player1TypeChosen = PlayerType::Player;
    PlayerType player2TypeChosen = PlayerType::Player;

    void StartGame();
    void ResetGame();

    int GetAIMove(bool t_player1);

    void DrawGame();
    void UpdateGame();

    void StartCameraRotation();
    bool RotateCamera();
    float cameraTimer = 0.0f;
    float cameraStartRot = 0.0f;
    const float CAMERA_ROTATION_DUR = 0.5f;
    bool canRotate = false;
    bool camRotating;

    void DrawPostGame();
    void UpdatePostGame();
    GameStates currentState = GameStates::PreGame;

    Board board;
    Team currentPlayer = Team::Red;
    int turn = 0;
    bool rotationOn = true;
    bool placed;

    Rectangle buttonStartRect;

    Team winner = Team::None;

    // Camera
    void ScreenShake(float t_shake, float t_duration);
    void UpdateShake();
    Camera2D camera;
    bool shaking = false;
    static const int MAX_OFFSET = 1;
    Vector3 shakeOffset;
    float shakeIntensity = 0.0f;
    float shakeDuration = 0;
    float GetRandFloat();
    // Pre-set Shake values
    static const int SHAKE_STRENGTH = 5.0f;
    static const int ROT_SHAKE_STRENGTH = 25.0f;

    std::map<Team, PlayerType> teamToType;
    std::map<Difficulties, int> diffToDepthMiniMax = {
        {Difficulties::Easy, 2},
        {Difficulties::Medium, 4},
        {Difficulties::Hard, 6}
    };
    std::map<Difficulties, int> diffToDepthMonteCarlo = {
        {Difficulties::Easy, 100},
        {Difficulties::Medium, 1000},
        {Difficulties::Hard, 10000}
    };

    Tree tree;
    int lastPlayerMove = 0;
};