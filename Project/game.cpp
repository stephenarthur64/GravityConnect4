#include "raylib.h"
#include "game.h"
#include <reasings.h>
#include <string>
#include <random>

void Game::Init()
{
    camera.rotation = 0.0f;
    camera.target = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
    camera.zoom = 1.0f;
    camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
    board.Init();
    turn = 0;
}

void Game::Draw()
{
    switch (currentState)
    {
    case GameStates::PreGame:
        DrawPreGame();
        break;
    case GameStates::Game:
        DrawGame();
        break;
    case GameStates::PostGame:
        DrawPostGame();
        break;
    }
}

void Game::Update()
{
    switch (currentState)
    {
    case GameStates::PreGame:
        UpdatePreGame();
        break;
    case GameStates::Game:
        UpdateGame();
        break;
    case GameStates::PostGame:
        UpdatePostGame();
        break;
    }
}

void Game::DrawPreGame()
{
    Rectangle buttonRect;
    buttonRect.width = (float)GetScreenWidth() / 2.0f;
    buttonRect.height = GetScreenHeight() / 7.0f;
    buttonRect.x = 0.0f;
    buttonRect.y = 0.0f;

    float fontSize = GetScreenHeight() * 0.05f;

    // Minimax difficulty
    std::string difficultyTextMiniMax = "MiniMax Difficulty - " + std::to_string(static_cast<int>(difficultyMiniMax));
    DrawText(difficultyTextMiniMax.c_str(), buttonRect.x + 35, buttonRect.y, fontSize, WHITE);

    buttonRect.y += fontSize;
    if (GuiButton(buttonRect, "Easy"))
    {
        difficultyMiniMax = Difficulties::Easy;
    }
    buttonRect.y += buttonRect.height;
    if (GuiButton(buttonRect, "Medium"))
    {
        difficultyMiniMax = Difficulties::Medium;
    }
    buttonRect.y += buttonRect.height;
    if (GuiButton(buttonRect, "Hard"))
    {
        difficultyMiniMax = Difficulties::Hard;
    }

    // Monte Carlo difficulty
    buttonRect.y += buttonRect.height;
    std::string difficultyTextMonteCarlo = "MonteCarlo Difficulty - " + std::to_string(static_cast<int>(difficultyMonteCarlo));
    DrawText(difficultyTextMonteCarlo.c_str(), buttonRect.x + 5, buttonRect.y, fontSize, WHITE);

    buttonRect.y += fontSize;
    if (GuiButton(buttonRect, "Easy"))
    {
        difficultyMonteCarlo = Difficulties::Easy;
    }
    buttonRect.y += buttonRect.height;
    if (GuiButton(buttonRect, "Medium"))
    {
        difficultyMonteCarlo = Difficulties::Medium;
    }
    buttonRect.y += buttonRect.height;
    if (GuiButton(buttonRect, "Hard"))
    {
        difficultyMonteCarlo = Difficulties::Hard;
    }

    // Start button
    Rectangle startRect;
    startRect.width = (float)GetScreenWidth() / 2.0f;
    startRect.height = GetScreenHeight() * 0.33f;
    startRect.x = startRect.width;
    startRect.y = GetScreenHeight() * 0.66f;
    if (GuiButton(startRect, "Start"))
    {
        StartGame();
    }

    Rectangle dropdownRect;
    dropdownRect.width = GetScreenWidth() * 0.25f;
    dropdownRect.height = GetScreenHeight() * 0.1f;
    dropdownRect.x = (float)GetScreenWidth() / 2.0f;

    dropdownRect.y = 0;
    DrawText("Red Team", dropdownRect.x, dropdownRect.y, dropdownRect.height / 2.0f, RED);

    dropdownRect.y += GetScreenHeight() * 0.1f;
    if (GuiDropdownBox(dropdownRect, "Player;MiniMax;Monty-Carlo", &player1TypeChosenInt, dropdownEditMode1))
    {
        dropdownEditMode1 = !dropdownEditMode1;
    }

    dropdownRect.y = 0;
    dropdownRect.x += dropdownRect.width;
    DrawText("Yellow Team", dropdownRect.x, dropdownRect.y, dropdownRect.height / 2.0f, YELLOW);

    dropdownRect.y += GetScreenHeight() * 0.1f;
    if (GuiDropdownBox(dropdownRect, "Player;MiniMax;Monty-Carlo", &player2TypeChosenInt, dropdownEditMode2))
    {
        dropdownEditMode2 = !dropdownEditMode2;
    }
}

void Game::UpdatePreGame()
{
}

void Game::StartGame()
{
    player1TypeChosen = static_cast<PlayerType>(player1TypeChosenInt);
    player2TypeChosen = static_cast<PlayerType>(player2TypeChosenInt);

    teamToType[Team::Red] = player1TypeChosen;
    teamToType[Team::Yellow] = player2TypeChosen;


    currentState = GameStates::Game;

    tree.BuildTree(board, currentPlayer, rotationOn);
}

void Game::ResetGame()
{
    tree.ResetTree();
    lastPlayerMove = -1;
    currentState = GameStates::Game;
    board.ClearBoard();
    currentPlayer = Team::Red;
    camera.rotation = 0.0f;
    turn = 0;
    rotationOn = true;
    canRotate = true;
}

int Game::GetAIMove()
{
    int move = 1;

    if (teamToType[currentPlayer] == PlayerType::MiniMax)
    {
        move = tree.GetMiniMaxMove(diffToDepthMiniMax[difficultyMiniMax], currentPlayer);
    }
    else if (teamToType[currentPlayer] == PlayerType::MonteCarlo)
    {
        move = tree.GetMonteCarloMove(diffToDepthMonteCarlo[difficultyMonteCarlo]);
    }

    return move;
}

void Game::DrawGame()
{
    board.DrawUi();
    switch (rotationOn)
    {
    case true:
        DrawText("Rotating: On", 10, GetScreenHeight() - 30, 30, GREEN);
        break;
    case false:
        DrawText("Rotating: Off", 10, GetScreenHeight() - 30, 30, RED);
        break;
    default:
        break;
    }

    int buttonStart = 0;
    if (board.GetDirection() == Directions::Left || board.GetDirection() == Directions::Right)
        buttonStart = 1;

    // Placing past this point
    if (!camRotating)
    {
        if (teamToType[currentPlayer] == PlayerType::Player)
        {
            for (int i = buttonStart; i < 7; i++)
            {
                if (GuiButton({ 80.0f + (90.0f * i), 30.0f, 60.0f, 30.0f }, "Drop"))
                {
                    placed = board.PlaceChip(i, currentPlayer);

                    if (placed)
                        tree.IncrementGameState(i);
                    lastPlayerMove = i;

                }
            }
        }
        else
        {
            int chosen = GetAIMove();

            if (chosen >= 0)
            {
                placed = board.PlaceChip(chosen, currentPlayer);

                if (placed)
                    tree.IncrementGameState(chosen);
            }
        }
    }

    BeginMode2D(camera);

    board.Draw();

    EndMode2D();
}

void Game::UpdateGame()
{
    UpdateShake();

    if (placed)
    {
        turn++;
        canRotate = true;
        if (currentPlayer == Team::Red)
        {
            currentPlayer = Team::Yellow;
        }
        else if (currentPlayer == Team::Yellow)
        {
            currentPlayer = Team::Red;
        }

        ScreenShake(SHAKE_STRENGTH, 5.0f);
        placed = false;
    }

    if (turn % 4 == 0 && turn > 0)
    {
        if (rotationOn && !camRotating && canRotate)
        {
            StartCameraRotation();
        }
    }

    if (RotateCamera())
    {
        board.Rotate();
    }

    if (IsKeyReleased(KEY_Q))
    {
        rotationOn = !rotationOn;
        board.ToggleRotating();
    }

    board.Update();
    Team winner = board.WholeBoardCheck();

    switch (winner)
    {
    case Team::None:
        break;
    case Team::Red:
        currentState = GameStates::PostGame;
        DrawText("Player Red wins!", (GetScreenWidth() / 2.0f) - 50.0f, GetScreenHeight() - 50, 30.0f, RED);
        break;
    case Team::Yellow:
        currentState = GameStates::PostGame;
        DrawText("Player Yellow wins!", (GetScreenWidth() / 2.0f) - 50.0f, GetScreenHeight() - 50, 30.0f, YELLOW);
        break;
    case Team::Draw:
        currentState = GameStates::PostGame;
        DrawText("It's a Draw!", (GetScreenWidth() / 2.0f) - 50.0f, GetScreenHeight() - 50, 30.0f, BLUE);
        break;
    default:
        break;
    }
}

void Game::StartCameraRotation()
{
    cameraStartRot = camera.rotation;
    cameraTimer = 0.0f;
    camRotating = true;
    canRotate = false;
}

bool Game::RotateCamera()
{
    if (!camRotating)
    {
        return false;
    }

    ScreenShake(SHAKE_STRENGTH, 1.0f);
    cameraTimer += GetFrameTime();
    if (cameraTimer >= CAMERA_ROTATION_DUR)
    {
        cameraTimer = CAMERA_ROTATION_DUR;
        camRotating = false;
        return true;
    }

    camera.rotation = EaseSineInOut(cameraTimer, cameraStartRot, 90.0f, CAMERA_ROTATION_DUR);

    return false;
}

void Game::DrawPostGame()
{
    BeginMode2D(camera);

    board.Draw();

    EndMode2D();

    if (GuiButton({ 200.0f, GetScreenHeight() - 50.0f, 60.0f, 30.0f }, "Replay"))
    {
        ResetGame();
        StartGame();
    }
    if (GuiButton({ 300.0f, GetScreenHeight() - 50.0f, 100.0f, 30.0f }, "Main Menu"))
    {
        ResetGame();
        currentState = GameStates::PreGame;
    }
}

void Game::UpdatePostGame()
{
    switch (currentPlayer)
    {
    case Team::Red:
        DrawText("Turn Red", GetScreenWidth() - 140.0f, 20, 20, RED);
        break;
    case Team::Yellow:
        DrawText("Turn Yellow", GetScreenWidth() - 140.0f, 20, 20, YELLOW);
        break;
    default:
        break;
    }
}

void Game::ScreenShake(float t_shake, float t_duration)
{
    shakeIntensity = t_shake;
    shakeDuration += t_duration;
    shaking = true;
}

void Game::UpdateShake()
{
    if (shaking && shakeDuration > 0)
    {
        shakeOffset.x = MAX_OFFSET * shakeIntensity * GetRandFloat();
        shakeOffset.y = MAX_OFFSET * shakeIntensity * GetRandFloat();
        shakeOffset.z = MAX_OFFSET * shakeIntensity * GetRandFloat();

        shakeIntensity *= 0.9f;  // Reduce intensity over time
        shakeDuration -= GetFrameTime();
    }
    else
    {
        shaking = false;
        shakeIntensity = 0.0f;
        shakeDuration = 0;

        shakeOffset.x = 0.0f;
        shakeOffset.y = 0.0f;
    }

    camera.offset = { GetScreenWidth() / 2.0f + shakeOffset.x, GetScreenHeight() / 2.0f + shakeOffset.y };
}

float Game::GetRandFloat()
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<float> dis(-1.0f, 1.0f);

    return dis(gen);
}
