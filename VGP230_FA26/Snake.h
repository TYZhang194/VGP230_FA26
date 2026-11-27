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

    bool turned = false;
    bool dead = false;
    bool won = false;

    int framecount = 0;

    Vector2 speed = Vector2{ TILE_SIZE, 0 };

    Vector2 bordergap = Vector2{
        (float)(screenWidth % TILE_SIZE),
        (float)(screenHeight % TILE_SIZE)
    };

    Vector2 min = Vector2{
        bordergap.x / 2,
        bordergap.y / 2
    };

    Vector2 max = Vector2{
        screenWidth - bordergap.x / 2,
        screenHeight - bordergap.y / 2
    };

    Vector2 indexToScreen(
        bool random = false,
        tuple<int, int> index = { -1, -1 })
    {
        int column = get<0>(index);
        int row = get<1>(index);

        if (random)
        {
            column = GetRandomValue(
                0, screenWidth / TILE_SIZE - 1);

            row = GetRandomValue(
                0, screenHeight / TILE_SIZE - 1);
        }

        return Vector2{
            min.x + column * TILE_SIZE,
            min.y + row * TILE_SIZE
        };
    }

    struct Line
    {
        Vector2 start;
        Vector2 end;

        Line(Vector2 s, Vector2 e)
        {
            start = s;
            end = e;
        }

        void Draw()
        {
            DrawLineV(start, end, GRAY);
        }
    };

    struct Pieces
    {
        Vector2 position = Vector2{ 0, 0 };
        Vector2 size = Vector2{ TILE_SIZE, TILE_SIZE };
        Color color = BLUE;

        void Update()
        {
            DrawRectangleV(position, size, color);
        }
    };

    vector<Line> grid;
    vector<Pieces> player;

    Pieces fruit;

    void Main();
    void Start();
    void Update();
    void SpawnFruit();
};