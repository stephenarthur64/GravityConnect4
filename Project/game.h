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

/// The overall manager of the game loop
class Game
{
public:
    void Init();
    void Draw();
    void Update();

private:

    // AI Thread
    /// The thread the AI is currently running on
    std::thread aiThread;
    void UpdateAi();
    void AiTurn();
    /// CHECK THIS ONE ------------
    std::atomic<bool> aiFinished = false;
    /// CHECK THIS ONE ------------
    bool aiThinking = false;
    /// The move the AI has just made
    int aiMove;

    /// Player 1's difficulty setting
    Difficulties difficultyP1 = Difficulties::Easy;
    /// Player 2's difficulty setting
    Difficulties difficultyP2 = Difficulties::Easy;

    void DrawPreGame();
    void UpdatePreGame();
    /// CHECK THIS ONE ----------------
    bool dropdownEditMode1 = false;
    /// CHECK THIS ONE ----------------
    bool difficultyDropdownEditMode1 = false;
    /// CHECK THIS ONE ----------------
    bool dropdownEditMode2 = false;
    /// CHECK THIS ONE ----------------
    bool difficultyDropdownEditMode2 = false;
    /// The player type chosen for Player 1
    int player1TypeChosenInt = 0;
    /// The difficulty chosen for Player 1
    int player1DifficultyChosenInt = 0;
    /// The player type chosen for Player 2
    int player2TypeChosenInt = 0;
    /// The difficulty chosen for Player 2
    int player2DifficultyChosenInt = 0;
    /// CHECK THIS ONE ----------------
    float spacing;
    /// Player 1's player type int converted to a PlayerType enum
    PlayerType player1TypeChosen = PlayerType::Player;
    /// Player 2's player type int converted to a PlayerType enum
    PlayerType player2TypeChosen = PlayerType::Player;

    void StartGame();
    void ResetGame();

    int GetAIMove(bool t_player1);

    void DrawGame();
    void UpdateGame();

    void StartCameraRotation();
    bool RotateCamera();
    /// The timer for the camera's rotation
    float cameraTimer = 0.0f;
    /// CHECK THIS ONE --------------------------
    float cameraStartRot = 0.0f;
    /// The duration of the camera rotation
    const float CAMERA_ROTATION_DUR = 0.5f;
    /// CHECK THIS ONE --------------------------
    bool canRotate = false;
    /// CHECK THIS ONE --------------------------
    bool camRotating;

    void DrawPostGame();
    void UpdatePostGame();
    /// The current game state
    GameStates currentState = GameStates::PreGame;

    /// The current game board
    Board board;
    /// The current player for this turn
    Team currentPlayer = Team::Red;
    /// The current turn in the game
    int turn = 0;
    /// If game board rotation has been enabled
    bool rotationOn = true;
    /// If a chip has been placed this turn
    bool placed;

    /// CHECK THIS ONE --------------------------
    Rectangle buttonStartRect;

    /// The team that one
    Team winner = Team::None;

    // Camera
    void ScreenShake(float t_shake, float t_duration);
    void UpdateShake();
    /// The game camera
    Camera2D camera;
    /// CHECK THIS ONE --------------------------
    bool shaking = false;
    /// CHECK THIS ONE --------------------------
    static const int MAX_OFFSET = 1;
    /// CHECK THIS ONE --------------------------
    Vector3 shakeOffset;
    /// CHECK THIS ONE --------------------------
    float shakeIntensity = 0.0f;
    /// CHECK THIS ONE --------------------------
    float shakeDuration = 0
    float GetRandFloat();
    // Pre-set Shake values
    /// CHECK THIS ONE --------------------------
    static const int SHAKE_STRENGTH = 5.0f;
    /// CHECK THIS ONE --------------------------
    static const int ROT_SHAKE_STRENGTH = 25.0f;

    /// The map to assign what player type each team is set to
    std::map<Team, PlayerType> teamToType;
    /// The map to what difficulty for MiniMax is associated with what depth value, also used for Monte-Carlo's depth
    std::map<Difficulties, int> diffToDepthMiniMax = {
        {Difficulties::Easy, 2},
        {Difficulties::Medium, 4},
        {Difficulties::Hard, 6}
    };
    /// The map to what difficulty for Monte-Carlo is associated with how many cycles
    std::map<Difficulties, int> diffToDepthMonteCarlo = {
        {Difficulties::Easy, 100},
        {Difficulties::Medium, 1000},
        {Difficulties::Hard, 10000}
    };

    /// The current search tree
    Tree tree;
    /// The last move used by the player
    int lastPlayerMove = 0;
};