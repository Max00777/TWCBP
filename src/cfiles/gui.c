#include "raylib.h"
#include "raymath.h"
#include "raygui.h"
#include "gui.h"
#include "main.h"

//display le menu tant qu'on appuies sur échap
void GuiDrawMenu(Border borders, Color color1, Color color2, MyContext *context, Font DEBUG_FONT, int *close){
    ShowCursor();

    BeginDrawing();

    //le fond (pr l'instant)
    ClearBackground(color1);
    DrawRectangleRec(borders.rect[0], color2);
    DrawRectangleRec(borders.rect[1], color2);
    DrawRectangleRec(borders.rect[2], color2);
    DrawRectangleRec(borders.rect[3], color2);

    GuiSetStyle(0, 16, 50);
    GuiSetFont(DEBUG_FONT);

    GuiSliderBar((Rectangle){GetScreenWidth()/2 - 300, GetScreenHeight()/2 - 100, 600, 50}, "250", "500", &context->max_speed, 250.0f, 500.0f);
    GuiSliderBar((Rectangle){GetScreenWidth()/2 - 300, GetScreenHeight()/2, 600, 50}, "0", "10", &context->probability, 0.0f, 10.0f);
    GuiSliderBar((Rectangle){GetScreenWidth()/2 - 300, GetScreenHeight()/2 + 100, 600, 50}, "0", "100", &context->volume, 0.0f, 5.0f);

    *close = (int)GuiButton((Rectangle){GetScreenWidth()/2- 300, GetScreenHeight()/2 + 200, 600, 75}, "Close Game");  

    DrawTextEx(DEBUG_FONT, TextFormat("Volume : %lf", context->volume * 20), (Vector2){10, 10}, 50, 1, RED);

    EndDrawing();

    HideCursor();
}