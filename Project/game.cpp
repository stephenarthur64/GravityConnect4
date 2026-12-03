#include "raylib.h"
#include "game.h"
#include <reasings.h>
#include <string>
#include <random>

/// Initialises the camera, board, UI spacing and loads UI style
void Game::Init()
{
    camera.rotation = 0.0f;
    camera.target = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
    camera.zoom = 1.0f;
    camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
    board.Init();
    turn = 0;

    spacing = GetScreenWidth() * 0.1f;

    GuiLoadStyle("Resources/cyber.rgs");

    Rectangle boardRect = board.GetRect();

    buttonStartRect.width = boardRect.width / 7.0f;
    buttonStartRect.height = 30.0f;
}

/// Selects the draw function for each game state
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

/// Selects the update function for each game state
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

/// Start a thread whenever the AI needs to figure out their move. If it's the players turn or the thread is already running don't start it
void Game::UpdateAi()
{
    if (teamToType[currentPlayer] == PlayerType::Player)
        return;

    if (camRotating || placed)
        return;

    // Start AI trhread
    if (!aiThinking)
    {
        aiThinking = true;
        aiFinished = false;

        aiThread = std::thread(&Game::AiTurn, this);
    }

    // If done reconnect
    if (aiFinished)
    {
        aiThread.join();

        aiThinking = false;
        aiFinished = false;

        if (aiMove >= 0)
        {
            placed = board.PlaceChip(aiMove, currentPlayer);

            if (placed)
            {
                tree.IncrementGameState(aiMove);
            }
        }
    }
}

/// Find the AI's move and say when it found its move
void Game::AiTurn()
{
    aiMove = GetAIMove(turn % 2 == 0);

    // Once done the pause
    aiFinished = true;
}

/// Draws the pre game, also processes UI interactions for beginning the game
void Game::DrawPreGame()
{
    Rectangle buttonRect;
    buttonRect.width = (float)GetScreenWidth() / 2.0f;
    buttonRect.height = GetScreenHeight() / 7.0f;
    buttonRect.x = 0.0f;
    buttonRect.y = 0.0f;

    float fontSize = GetScreenHeight() * 0.05f;

    // Start button
    Rectangle startRect;
    startRect.width = GetScreenWidth() * 0.4f;
    startRect.height = GetScreenHeight() * 0.25f;
    startRect.x = GetScreenWidth() * 0.5f - startRect.width / 2.0f;
    startRect.y = GetScreenHeight() * 0.66f;
    if (GuiButton(startRect, "Start"))
    {
        StartGame();
    }

    // Player 1 dropdown
    Rectangle dropdownRect;
    dropdownRect.width = GetScreenWidth() * 0.25f;
    dropdownRect.height = GetScreenHeight() * 0.1f;
    dropdownRect.x = (float)GetScreenWidth() / 2.0f - dropdownRect.width - spacing;
    const float startY = GetScreenHeight() * 0.1f;

    dropdownRect.y = startY;
    DrawText("Red Team", dropdownRect.x, dropdownRect.y, dropdownRect.height / 2.0f, RED);

    dropdownRect.y += GetScreenHeight() * 0.1f;
    if (GuiDropdownBox(dropdownRect, "Player;MiniMax;Monty-Carlo", &player1TypeChosenInt, dropdownEditMode1))
    {
        dropdownEditMode1 = !dropdownEditMode1;
    }

    // AI Chosen
    Rectangle difficultyRect;
    difficultyRect.height = dropdownRect.height;
    difficultyRect.width = GetScreenWidth() * 0.1f;
    difficultyRect.x = dropdownRect.x - difficultyRect.width;
    difficultyRect.y = dropdownRect.y;
    if (player1TypeChosenInt != 0)
    {
        if (GuiDropdownBox(difficultyRect, "Easy;Madium;Hard", &player1DifficultyChosenInt, difficultyDropdownEditMode1))
        {
            difficultyDropdownEditMode1 = !difficultyDropdownEditMode1;
        }
    }

    // Player 2 dropdown
    dropdownRect.y = startY;
    dropdownRect.x += dropdownRect.width + spacing;
    DrawText("Yellow Team", dropdownRect.x, dropdownRect.y, dropdownRect.height / 2.0f, YELLOW);

    dropdownRect.y += GetScreenHeight() * 0.1f;
    if (GuiDropdownBox(dropdownRect, "Player;MiniMax;Monty-Carlo", &player2TypeChosenInt, dropdownEditMode2))
    {
        dropdownEditMode2 = !dropdownEditMode2;
    }

    // AI Chosen
    difficultyRect.width = GetScreenWidth() * 0.1f;
    difficultyRect.x = dropdownRect.x + difficultyRect.width + spacing * 1.5f;
    if (player2TypeChosenInt != 0)
    {
        if (GuiDropdownBox(difficultyRect, "Easy;Madium;Hard", &player2DifficultyChosenInt, difficultyDropdownEditMode2))
        {
            difficultyDropdownEditMode2 = !difficultyDropdownEditMode2;
        }
    }

}

/// Updates the pre game
void Game::UpdatePreGame()
{
}

/// Starts the game
void Game::StartGame()
{
    player1TypeChosen = static_cast<PlayerType>(player1TypeChosenInt);
    player2TypeChosen = static_cast<PlayerType>(player2TypeChosenInt);

    difficultyP1 = static_cast<Difficulties>(player1DifficultyChosenInt);
    difficultyP2 = static_cast<Difficulties>(player2DifficultyChosenInt);

    teamToType[Team::Red] = player1TypeChosen;
    teamToType[Team::Yellow] = player2TypeChosen;


    currentState = GameStates::Game;

    tree.BuildTree(board, currentPlayer, rotationOn);
}

/// Resets the game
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

/// Gets the next move for the AI player, either MiniMax or Monte-Carlo

/// @param t_player1 If the AI player is player 1
/// @return The move chosen by the AI
int Game::GetAIMove(bool t_player1)
{
    int move = 1;
    Difficulties diff;

    if (t_player1)
        diff = difficultyP1;
    else
        diff = difficultyP2;

    if (teamToType[currentPlayer] == PlayerType::MiniMax)
    {
        move = tree.GetMiniMaxMove(diffToDepthMiniMax[diff], currentPlayer);
    }
    else if (teamToType[currentPlayer] == PlayerType::MonteCarlo)
    {
        move = tree.GetMonteCarloMove(diffToDepthMonteCarlo[diff], diffToDepthMiniMax[diff]);
    }

    return move;
}

/// Draws the main game
void Game::DrawGame()
{
    std::string turnText;
    Color turnTextColor;
    switch (currentPlayer)
    {
    case Team::Red:
        turnText = "Turn Red";
        turnTextColor = RED;
        break;
    case Team::Yellow:
        turnText = "Turn Yellow";
        turnTextColor = YELLOW;
        break;
    default:
        break;
    }

    float textWidth = MeasureText(turnText.c_str(), 20);
    DrawText(turnText.c_str(), GetScreenWidth() * 0.5f - textWidth * 0.5f, 20, 20, turnTextColor);

    // board.DrawUi();
    //switch (rotationOn)
    //{
    //case true:
    //    DrawText("Rotating: On", 10, GetScreenHeight() - 30, 30, GREEN);
    //    break;
    //case false:
    //    DrawText("Rotating: Off", 10, GetScreenHeight() - 30, 30, RED);
    //    break;
    //default:
    //    break;
    //}

    buttonStartRect.y = board.GetRect().y - buttonStartRect.height;
    buttonStartRect.x = board.GetRect().x;
    int buttonStart = 0;
    if (board.GetDirection() == Directions::Left || board.GetDirection() == Directions::Right)
    {
        buttonStartRect.x = board.GetRect().x - buttonStartRect.width * 0.5f;
        buttonStartRect.y = board.GetRect().y - buttonStartRect.height * 1.62f;
        buttonStart = 1;
    }


    // Placing past this point
    if (!camRotating)
    {
        if (teamToType[currentPlayer] == PlayerType::Player)
        {
            for (int i = buttonStart; i < 7; i++)
            {
                Rectangle buttonRect = buttonStartRect;
                buttonRect.x = buttonStartRect.x + (buttonStartRect.width * i);
                if (GuiButton(buttonRect, "Drop"))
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
            UpdateAi();

            std::string aiText = "AI Thinking...";
            float aiTextWidth = MeasureText(aiText.c_str(), 20);
            DrawText(aiText.c_str(), GetScreenWidth() * 0.5f - aiTextWidth * 0.5f, GetScreenHeight() * 0.1f, 20, WHITE);
        }
    }

    BeginMode2D(camera);

    board.Draw();

    EndMode2D();
}

/// Updates the main gameplay loop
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

    //if (IsKeyReleased(KEY_Q))
    //{
    //    rotationOn = !rotationOn;
    //    board.ToggleRotating();
    //}

    board.Update();
    winner = board.WholeBoardCheck();

    if (winner != Team::None)
        currentState = GameStates::PostGame;
}

/// Begins rotating the camera
void Game::StartCameraRotation()
{
    cameraStartRot = camera.rotation;
    cameraTimer = 0.0f;
    camRotating = true;
    canRotate = false;
}

/// Rotates the game camera

/// @return If the rotation timer is finished
bool Game::RotateCamera()
{
    if (!camRotating)
    {
        return false;
    }

    ScreenShake(ROT_SHAKE_STRENGTH, 1.0f);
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

/// Draws the post game
void Game::DrawPostGame()
{
    BeginMode2D(camera);

    board.Update();
    board.Draw();

    EndMode2D();

    Rectangle endPanel;
    endPanel.width = GetScreenWidth() * 0.5f;
    endPanel.height = GetScreenHeight() * 0.1f;
    endPanel.x = GetScreenWidth() * 0.5f - endPanel.width * 0.5f;
    endPanel.y = GetScreenHeight() * 0.1f - endPanel.height * 0.5f;

    DrawRectangleRounded(endPanel, 0.2f, 5, DARKBLUE);
    DrawRectangleRoundedLinesEx(endPanel, 0.2f, 5, 5, BLUE);
    std::string winText;
    Color winColor;
    // Opposites
    if (winner == Team::Red)
    {
        winText = "Red Team Wins!";
        winColor = RED;
    }
    else if (winner == Team::Yellow)
    {
        winText = "Yellow Team Wins!";
        winColor = YELLOW;
    }
    else
    {
        winText = "It's A Draw!";
        winColor = BLACK;
    }

    float textWidth = MeasureText(winText.c_str(), 30);
    DrawText(winText.c_str(), GetScreenWidth() * 0.5f - textWidth * 0.5f, GetScreenHeight() * 0.1f - 30.0f * 0.5f, 30, winColor);

    // Return menu buttons
    Rectangle menuRect;
    menuRect.width = 100.0f;
    menuRect.height = 30.0f;
    menuRect.x = GetScreenWidth() * 0.5f - menuRect.width * 0.5f;
    menuRect.y = GetScreenHeight() - menuRect.height * 3;

    if (GuiButton(menuRect, "Replay"))
    {
        ResetGame();
        StartGame();
    }

    menuRect.y = GetScreenHeight() - menuRect.height * 2.0f;
    if (GuiButton(menuRect, "Main Menu"))
    {
        ResetGame();
        currentState = GameStates::PreGame;
    }
}

/// Updates the post game
void Game::UpdatePostGame()
{
    
}

/// Start a screen shake or increase the current shake duration
void Game::ScreenShake(float t_shake, float t_duration)
{
    shakeIntensity = t_shake;
    shakeDuration += t_duration;
    shaking = true;
}

/// Move the camera around randomly depending on intensity.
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

/// Returns a random float
float Game::GetRandFloat()
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<float> dis(-1.0f, 1.0f);

    return dis(gen);
}
