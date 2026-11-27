#include "Snake.h"
#include "raymath.h"


// autoplay function to be added
void Snake::Main()
{
    InitWindow(screenWidth, screenHeight, "Snake Game");
    SetTargetFPS(60);

    Start();

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        Update();

        EndDrawing();
    }

    CloseWindow();
}

void Snake::Start()
{
    grid.clear();
    player.clear();

    framecount = 0;
    turned = false;
    dead = false;
    won = false;

    speed = Vector2{ TILE_SIZE, 0 };

    // Vertical grid lines.
    for (int i = 0; i <= screenWidth / TILE_SIZE; i++)
    {
        float x = min.x + i * TILE_SIZE;

        Vector2 s = Vector2{ x, min.y };
        Vector2 e = Vector2{ x, max.y };

        grid.push_back(Line(s, e));
    }

    // Horizontal grid lines.
    for (int i = 0; i <= screenHeight / TILE_SIZE; i++)
    {
        float y = min.y + i * TILE_SIZE;

        Vector2 s = Vector2{ min.x, y };
        Vector2 e = Vector2{ max.x, y };

        grid.push_back(Line(s, e));
    }

    Pieces head;
    head.color = DARKBLUE;
    head.position = indexToScreen(true);

    player.push_back(head);

    SpawnFruit();
}

void Snake::SpawnFruit()
{
    fruit.color = RED;

    bool occupied;

    do
    {
        fruit.position = indexToScreen(true);
        occupied = false;

        for (Pieces p : player)
        {
            if (Vector2Equals(p.position, fruit.position))
            {
                occupied = true;
                break;
            }
        }
    } while (occupied);
}

void Snake::Update()
{
    int totalCells =
        (screenWidth / TILE_SIZE) *
        (screenHeight / TILE_SIZE);

    if ((dead || won) && IsKeyPressed(KEY_R))
    {
        Start();
    }

    if (!dead && !won)
    {
        // Allow one turn per movement step.
        if (!turned)
        {
            if (IsKeyPressed(KEY_UP) && speed.y == 0)
            {
                speed = Vector2{ 0, -TILE_SIZE };
                turned = true;
            }
            else if (IsKeyPressed(KEY_DOWN) && speed.y == 0)
            {
                speed = Vector2{ 0, TILE_SIZE };
                turned = true;
            }
            else if (IsKeyPressed(KEY_LEFT) && speed.x == 0)
            {
                speed = Vector2{ -TILE_SIZE, 0 };
                turned = true;
            }
            else if (IsKeyPressed(KEY_RIGHT) && speed.x == 0)
            {
                speed = Vector2{ TILE_SIZE, 0 };
                turned = true;
            }
        }

        framecount++;

        if (framecount >= 20)
        {
            framecount = 0;

            Vector2 nextPosition =
                Vector2Add(player[0].position, speed);

            bool eating =
                Vector2Equals(nextPosition, fruit.position);

            // Check for border collision.
            if (nextPosition.x < min.x ||
                nextPosition.x + TILE_SIZE > max.x ||
                nextPosition.y < min.y ||
                nextPosition.y + TILE_SIZE > max.y)
            {
                dead = true;
            }

            // The tail vacates its cell unless we eat fruit.
            int bodyLimit = (int)player.size();

            if (!eating)
            {
                bodyLimit--;
            }

            // Check for body collision.
            for (int i = 1; i < bodyLimit; i++)
            {
                if (Vector2Equals(
                    nextPosition, player[i].position))
                {
                    dead = true;
                    break;
                }
            }

            if (!dead)
            {
                Vector2 oldTailPosition =
                    player.back().position;

                // Move the body backwards through the vector.
                for (int i = (int)player.size() - 1; i > 0; i--)
                {
                    player[i].position =
                        player[i - 1].position;
                }

                player[0].position = nextPosition;

                if (eating)
                {
                    Pieces body;
                    body.color = BLUE;
                    body.position = oldTailPosition;

                    player.push_back(body);

                    if ((int)player.size() >= totalCells)
                    {
                        won = true;
                    }
                    else
                    {
                        SpawnFruit();
                    }
                }
            }

            turned = false;
        }
    }

    // Draw the game.
    for (Line l : grid)
    {
        l.Draw();
    }

    if (!won)
    {
        fruit.Update();
    }

    for (Pieces p : player)
    {
        p.Update();
    }

    if (dead || won)
    {
        const char* message;

        if (won)
        {
            message = "YOU WIN! - Press R to restart";
        }
        else
        {
            message = "GAME OVER - Press R to restart";
        }

        int fontSize = 40;
        int textWidth = MeasureText(message, fontSize);

        DrawRectangle(
            0,
            screenHeight / 2 - 40,
            screenWidth,
            80,
            Fade(RAYWHITE, 0.9f)
        );

        DrawText(
            message,
            (screenWidth - textWidth) / 2,
            screenHeight / 2 - fontSize / 2,
            fontSize,
            dead ? RED : DARKGREEN
        );
    }
}