#include "Snake.h"
#include <queue>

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
    score = 0;
    autoplayTime = 0.0f;

    turned = false;
    dead = false;
    won = false;
    yellowAvailable = false;
    waitingForInput = true;
    speed = Vector2{ TILE_SIZE, 0 };

    // Vertical grid lines.
    for (int i = 0; i <= columns; i++)
    {
        float x = min.x + i * TILE_SIZE;
        grid.push_back(Line(Vector2{ x, min.y }, Vector2{ x, max.y }));
    }

    // Horizontal grid lines.
    for (int i = 0; i <= rows; i++)
    {
        float y = min.y + i * TILE_SIZE;
        grid.push_back(Line(Vector2{ min.x, y }, Vector2{ max.x, y }));
    }

    Pieces head;
    head.color = DARKBLUE;
    head.position = indexToScreen(true);
    player.push_back(head);

    SpawnFruit();
    SpawnYellowFruit();
}

bool Snake::Same(Vector2 a, Vector2 b)
{
    return a.x == b.x && a.y == b.y;
}

Vector2 Snake::ScreenToIndex(Vector2 position)
{
    return Vector2{ (position.x - min.x) / TILE_SIZE, (position.y - min.y) / TILE_SIZE };
}

vector<Vector2> Snake::EmptyCells(bool avoidRed, bool avoidYellow)
{
    vector<Vector2> empty;

    for (int row = 0; row < rows; row++)
    {
        for (int column = 0; column < columns; column++)
        {
            Vector2 position = indexToScreen(false, { column, row });
            bool occupied = false;

            for (const Pieces& piece : player)
            {
                if (Same(position, piece.position))
                {
                    occupied = true;
                    break;
                }
            }

            if (avoidRed && Same(position, fruit.position))
                occupied = true;

            if (avoidYellow && yellowAvailable && Same(position, yellowFruit.position))
                occupied = true;

            if (!occupied)
                empty.push_back(position);
        }
    }

    return empty;
}

void Snake::SpawnFruit()
{
    vector<Vector2> empty = EmptyCells(false, true);

    // Remove yellow fruit if red fruit needs its space.
    if (empty.empty() && yellowAvailable)
    {
        yellowAvailable = false;
        empty = EmptyCells(false, false);
    }

    if (empty.empty())
    {
        won = true;
        return;
    }

    int index = GetRandomValue(0, (int)empty.size() - 1);
    fruit.position = empty[index];
    fruit.color = RED;
}

void Snake::SpawnYellowFruit()
{
    yellowAvailable = false;
    vector<Vector2> empty = EmptyCells(true, false);

    if (!empty.empty())
    {
        int index = GetRandomValue(0, (int)empty.size() - 1);
        yellowFruit.position = empty[index];
        yellowFruit.color = YELLOW;
        yellowAvailable = true;
    }
}

void Snake::HandleInput()
{
    if (turned)
        return;

    Vector2 newSpeed = speed;
    bool pressed = false;

    if (IsKeyPressed(KEY_UP))
    {
        newSpeed = Vector2{ 0, -TILE_SIZE };
        pressed = true;
    }
    else if (IsKeyPressed(KEY_DOWN))
    {
        newSpeed = Vector2{ 0, TILE_SIZE };
        pressed = true;
    }
    else if (IsKeyPressed(KEY_LEFT))
    {
        newSpeed = Vector2{ -TILE_SIZE, 0 };
        pressed = true;
    }
    else if (IsKeyPressed(KEY_RIGHT))
    {
        newSpeed = Vector2{ TILE_SIZE, 0 };
        pressed = true;
    }

    if (!pressed)
        return;

    // Prevent reversing when the snake has a body.
    if (player.size() > 1 && newSpeed.x == -speed.x && newSpeed.y == -speed.y)
        return;

    if (waitingForInput)
    {
        vector<Vector2> body;

        for (const Pieces& piece : player)
            body.push_back(ScreenToIndex(piece.position));

        Vector2 next = { body[0].x + newSpeed.x / TILE_SIZE, body[0].y + newSpeed.y / TILE_SIZE };
        bool growing = Same(next, ScreenToIndex(fruit.position));

        if (!CanMove(body, next, growing))
            return;

        waitingForInput = false;
        framecount = 0;
    }

    speed = newSpeed;
    turned = true;
}

void Snake::Update()
{
    if ((dead || won) && IsKeyPressed(KEY_R))
        Start();

    if (!dead && !won)
    {
        if (autoplayTime > 0.0f)
        {
            autoplayTime -= GetFrameTime();

            if (autoplayTime <= 0.0f)
            {
                autoplayTime = 0.0f;
                turned = false;
                SpawnYellowFruit();
            }
        }

        if (autoplayTime <= 0.0f)
            HandleInput();

        if (!waitingForInput)
        {
            framecount++;

            if (framecount >= 20)
            {
                framecount = 0;

                if (autoplayTime > 0.0f)
                    Autoplay();

                Move();
            }
        }
    }

    Draw();
}

void Snake::Move()
{
    Vector2 nextPosition = { player[0].position.x + speed.x, player[0].position.y + speed.y };
    bool eating = Same(nextPosition, fruit.position);

    // Border collision.
    if (nextPosition.x < min.x || nextPosition.x + TILE_SIZE > max.x ||
        nextPosition.y < min.y || nextPosition.y + TILE_SIZE > max.y)
    {
        dead = true;
    }

    // The tail moves away unless the snake is growing.
    int bodyLimit = (int)player.size();

    if (!eating)
        bodyLimit--;

    // Body collision.
    for (int i = 1; i < bodyLimit; i++)
    {
        if (Same(nextPosition, player[i].position))
        {
            dead = true;
            break;
        }
    }

    if (!dead)
    {
        Vector2 oldTailPosition = player.back().position;

        for (int i = (int)player.size() - 1; i > 0; i--)
            player[i].position = player[i - 1].position;

        player[0].position = nextPosition;

        // Red fruit grows the snake and increases the score.
        if (eating)
        {
            Pieces body;
            body.color = BLUE;
            body.position = oldTailPosition;
            player.push_back(body);
            score++;

            if ((int)player.size() >= totalCells)
            {
                won = true;
                yellowAvailable = false;
                autoplayTime = 0.0f;
            }
            else
            {
                SpawnFruit();
            }
        }

        // Yellow fruit activates autoplay.
        if (!won && yellowAvailable && Same(player[0].position, yellowFruit.position))
        {
            yellowAvailable = false;
            autoplayTime = 10.0f;
        }
    }

    turned = false;
}

void Snake::Draw()
{
    for (Line& line : grid)
        line.Draw();

    if (!won)
    {
        fruit.Update();

        if (yellowAvailable)
        {
            yellowFruit.Update();
            DrawRectangleLines((int)yellowFruit.position.x, (int)yellowFruit.position.y,
                TILE_SIZE, TILE_SIZE, ORANGE);
        }
    }

    for (Pieces& piece : player)
        piece.Update();

    // Score and timer panel.
    DrawRectangle(0, 0, screenWidth, 45, Fade(RAYWHITE, 0.9f));
    DrawText(TextFormat("Score: %i", score), 15, 10, 25, DARKBLUE);
    DrawText(TextFormat("Autoplay: %.1f s", autoplayTime), 220, 10, 25,
        autoplayTime > 0.0f ? DARKGREEN : GRAY);

    if (waitingForInput && !dead && !won)
    {
        const char* message = "Press an arrow key to move";
        int fontSize = 30;
        int textWidth = MeasureText(message, fontSize);

        DrawRectangle(0, screenHeight / 2 - 30, screenWidth, 60, Fade(RAYWHITE, 0.9f));
        DrawText(message, (screenWidth - textWidth) / 2,
            screenHeight / 2 - fontSize / 2, fontSize, DARKBLUE);
    }

    if (dead || won)
    {
        const char* message = won ? "YOU WIN! - Press R to restart" : "GAME OVER - Press R to restart";
        int fontSize = 40;
        int textWidth = MeasureText(message, fontSize);

        DrawRectangle(0, screenHeight / 2 - 40, screenWidth, 80, Fade(RAYWHITE, 0.9f));
        DrawText(message, (screenWidth - textWidth) / 2,
            screenHeight / 2 - fontSize / 2, fontSize, dead ? RED : DARKGREEN);
    }
}

void Snake::Autoplay()
{
    // Convert screen positions to grid coordinates.
    vector<Vector2> body;

    for (const Pieces& piece : player)
        body.push_back(ScreenToIndex(piece.position));

    Vector2 direction = { speed.x / TILE_SIZE, speed.y / TILE_SIZE };
    Vector2 choice = ChooseDirection(body, ScreenToIndex(fruit.position), direction);
    speed = Vector2{ choice.x * TILE_SIZE, choice.y * TILE_SIZE };
}

bool Snake::CanMove(const vector<Vector2>& body, Vector2 next, bool growing)
{
    if (next.x < 0 || next.x >= columns || next.y < 0 || next.y >= rows)
        return false;

    int limit = (int)body.size();

    if (!growing)
        limit--;

    for (int i = 0; i < limit; i++)
    {
        if (Same(next, body[i]))
            return false;
    }

    return true;
}

vector<Vector2> Snake::FindPath(const vector<Vector2>& body, Vector2 target, bool allowTail, Vector2 direction)
{
    // Breadth-first search.
    vector<bool> blocked(totalCells, false);
    vector<int> parent(totalCells, -1);
    queue<int> pending;

    int limit = (int)body.size();

    if (allowTail)
        limit--;

    for (int i = 1; i < limit; i++)
    {
        int cell = (int)body[i].y * columns + (int)body[i].x;
        blocked[cell] = true;
    }

    int start = (int)body[0].y * columns + (int)body[0].x;
    int goal = (int)target.y * columns + (int)target.x;

    parent[start] = start;
    pending.push(start);

    const int dx[4] = { 1, -1, 0, 0 };
    const int dy[4] = { 0, 0, 1, -1 };

    while (!pending.empty())
    {
        int current = pending.front();
        pending.pop();

        if (current == goal)
            break;

        int x = current % columns;
        int y = current / columns;

        for (int i = 0; i < 4; i++)
        {
            // Prevent reversing on the first step.
            if (current == start && dx[i] == -direction.x && dy[i] == -direction.y)
                continue;

            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx < 0 || nx >= columns || ny < 0 || ny >= rows)
                continue;

            int next = ny * columns + nx;

            if (blocked[next] || parent[next] != -1)
                continue;

            parent[next] = current;
            pending.push(next);
        }
    }

    vector<Vector2> path;

    if (parent[goal] == -1)
        return path;

    int current = goal;

    // Reconstruct the route backwards.
    while (current != start)
    {
        path.push_back(Vector2{ (float)(current % columns), (float)(current / columns) });
        current = parent[current];
    }

    // Reverse without <algorithm>.
    for (int i = 0; i < (int)path.size() / 2; i++)
    {
        int opposite = (int)path.size() - 1 - i;
        Vector2 temporary = path[i];
        path[i] = path[opposite];
        path[opposite] = temporary;
    }

    return path;
}

int Snake::OpenSpace(const vector<Vector2>& body)
{
    vector<bool> visited(totalCells, false);
    queue<int> pending;

    // Treat the simulated body as blocked.
    for (int i = 1; i < (int)body.size(); i++)
    {
        int cell = (int)body[i].y * columns + (int)body[i].x;
        visited[cell] = true;
    }

    int start = (int)body[0].y * columns + (int)body[0].x;
    visited[start] = true;
    pending.push(start);

    int count = 0;
    const int dx[4] = { 1, -1, 0, 0 };
    const int dy[4] = { 0, 0, 1, -1 };

    while (!pending.empty())
    {
        int current = pending.front();
        pending.pop();
        count++;

        int x = current % columns;
        int y = current / columns;

        for (int i = 0; i < 4; i++)
        {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx < 0 || nx >= columns || ny < 0 || ny >= rows)
                continue;

            int next = ny * columns + nx;

            if (!visited[next])
            {
                visited[next] = true;
                pending.push(next);
            }
        }
    }

    return count;
}

Vector2 Snake::ChooseDirection(const vector<Vector2>& body, Vector2 target, Vector2 direction)
{
    Vector2 head = body[0];

    // First, find a shortest route to red fruit.
    vector<Vector2> path = FindPath(body, target, false, direction);

    if (!path.empty())
    {
        vector<Vector2> simulated = body;
        Vector2 simulatedDirection = direction;
        bool safe = true;

        // Simulate following the route.
        for (Vector2 next : path)
        {
            bool growing = Same(next, target);

            if (!CanMove(simulated, next, growing))
            {
                safe = false;
                break;
            }

            simulatedDirection = Vector2{ next.x - simulated[0].x, next.y - simulated[0].y };
            simulated.insert(simulated.begin(), next);

            if (!growing)
                simulated.pop_back();
        }

        if (safe)
        {
            bool full = (int)simulated.size() >= totalCells;

            // Check for an escape route after eating.
            vector<Vector2> escape = FindPath(simulated, simulated.back(), true, simulatedDirection);

            if (full || !escape.empty())
                return Vector2{ path[0].x - head.x, path[0].y - head.y };
        }
    }

    // If the fruit route is unsafe, try following the tail.
    path = FindPath(body, body.back(), true, direction);

    if (!path.empty() && !Same(path[0], target) && CanMove(body, path[0], false))
        return Vector2{ path[0].x - head.x, path[0].y - head.y };

    // Otherwise, choose a legal move with the most open space.
    Vector2 options[4] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
    Vector2 best = direction;
    int bestSpace = -1;

    for (Vector2 option : options)
    {
        if (option.x == -direction.x && option.y == -direction.y)
            continue;

        Vector2 next = { head.x + option.x, head.y + option.y };
        bool growing = Same(next, target);

        if (!CanMove(body, next, growing))
            continue;

        vector<Vector2> simulated = body;
        simulated.insert(simulated.begin(), next);

        if (!growing)
            simulated.pop_back();

        int space = OpenSpace(simulated);

        if (space > bestSpace)
        {
            bestSpace = space;
            best = option;
        }
    }

    // Normal collision handling ends the game if no legal move exists.
    return best;
}