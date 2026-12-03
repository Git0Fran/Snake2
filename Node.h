#include "raylib.h"
#include <string>


struct Node
{
    int row, col;
    Vector2 position;
    float size; // NODE_SIZE x NODE_SIZE
    Color outlineColor = GRAY;
    Color fillColor = DARKGRAY; // for blocked nodes
    bool blocked = false;
    bool startEnd = false;
    Node* parent = nullptr; //node that led to this node in the path finding
    int step = -1;

    bool visited = false; //VIsited this node or not


    std::string text = "";

    // row, col, position, size
    Node(int r, int c, Vector2 pos, float s)
    {
        row = r;
        col = c;
        position = pos;
        size = s;
    }



    void DrawPath()
    {
        DrawRectangle(position.x, position.y, size, size, fillColor);
    }


    void Draw()
    {
        if (blocked || startEnd)
            DrawRectangle(position.x, position.y, size, size, fillColor);

        DrawRectangleLines(position.x, position.y, size, size, outlineColor);





        int textHeight = 20;
        int textWidth = MeasureText(text.c_str(), textHeight);

        DrawText(text.c_str(),
            position.x + size / 2 - textWidth / 2,
            position.y + size / 2 - textHeight / 2,
            textHeight,
            BLACK);
    }
};