#pragma once

#include <vector>
#include <tuple>
#include "raylib.h"

using namespace std;

class Snake
{
public:
    static const int TILE_SIZE = 73;
    static const int screenWidth = 1600;
    static const int screenHeight = 1200;
    static const int HUD_HEIGHT = 60;

    static const int columns = screenWidth / TILE_SIZE;
    static const int rows = (screenHeight - HUD_HEIGHT) / TILE_SIZE;
    static const int totalCells = columns * rows;

    bool turned = false;
    bool dead = false;
    bool won = false;
    bool yellowAvailable = false;
    bool waitingForInput = true;

    int framecount = 0;
    int score = 0;
    float autoplayTime = 0.0f;

    Vector2 speed = { TILE_SIZE, 0 };
    Vector2 bordergap = { (float)(screenWidth % TILE_SIZE), (float)((screenHeight - HUD_HEIGHT) % TILE_SIZE) };
    Vector2 min = { bordergap.x / 2, HUD_HEIGHT + bordergap.y / 2 };
    Vector2 max = { min.x + columns * TILE_SIZE, min.y + rows * TILE_SIZE };

    Vector2 indexToScreen(bool random = false, tuple<int, int> index = { -1, -1 })
    {
        int column = get<0>(index);
        int row = get<1>(index);

        if (random)
        {
            column = GetRandomValue(0, columns - 1);
            row = GetRandomValue(0, rows - 1);
        }

        return Vector2{ min.x + column * TILE_SIZE, min.y + row * TILE_SIZE };
    }

    struct Line
    {
        Vector2 start;
        Vector2 end;

        Line(Vector2 s, Vector2 e) : start(s), end(e) {}

        void Draw()
        {
            DrawLineV(start, end, GRAY);
        }
    };

    struct Pieces
    {
        Vector2 position = { 0, 0 };
        Vector2 size = { TILE_SIZE, TILE_SIZE };
        Color color = BLUE;

        void Update()
        {
            DrawRectangleV(position, size, color);
        }
    };

    vector<Line> grid;
    vector<Pieces> player;
    Pieces fruit;
    Pieces yellowFruit;

    void Main();
    void Start();
    void Update();
    void Draw();
    void HandleInput();
    void Move();
    void SpawnFruit();
    void SpawnYellowFruit();

    vector<Vector2> EmptyCells(bool avoidRed, bool avoidYellow);
    bool Same(Vector2 a, Vector2 b);
    Vector2 ScreenToIndex(Vector2 position);

    // Autoplay.
    void Autoplay();
    bool CanMove(const vector<Vector2>& body, Vector2 next, bool growing);
    vector<Vector2> FindPath(const vector<Vector2>& body, Vector2 target, bool allowTail, Vector2 direction);
    int OpenSpace(const vector<Vector2>& body);
    Vector2 ChooseDirection(const vector<Vector2>& body, Vector2 target, Vector2 direction);
};