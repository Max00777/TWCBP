#include "raylib.h"
#include "raymath.h"
#include "raygui.h"
#include "gui.h"

//display le menu tant qu'on appuies sur échap
        /*while(IsKeyDown(KEY_ESCAPE)){
            player.inmenu = true;
            ShowCursor();

            BeginDrawing();

            //aficher le fond et le fond du menu
            ClearBackground(myBlue);
            DrawTexturePro(BG_TEXTURE, (Rectangle){0, 0, BG_TEXTURE.width, BG_TEXTURE.height}, (Rectangle){0, 0, SCR_WIDTH, SCR_HEIGHT}, (Vector2){0, 0}, 0.0f, WHITE); 
            DrawRectangle((SCR_WIDTH/2)-(menu_width/2) , (SCR_HEIGHT/2)-(menu_height/2), menu_width, menu_height, otherBlack);
            DrawRectangleRec(borders.rect[0], myBlack);
            DrawRectangleRec(borders.rect[1], myBlack);
            DrawRectangleRec(borders.rect[2], myBlack);
            DrawRectangleRec(borders.rect[3], myBlack);

            DrawRectangleLinesEx((Rectangle){(SCR_WIDTH/2)-(200), (SCR_HEIGHT/2)-(100), 400, 200}, 1.5, WHITE); 

            EndDrawing();
        }*/