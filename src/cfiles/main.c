#include <raylib.h>
#include <raymath.h>
#include "raygui.h"
#include <stdio.h>
#include <stdlib.h>
#include "roam.h"
#include "game.h"

int main(){
    const int currentm = GetCurrentMonitor();

    const int screen_width = GetMonitorWidth(currentm);
    const int screen_height = GetMonitorHeight(currentm);

    //initialiser fenetre
    InitWindow(screen_width, screen_height, "test");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    //initialiser le son :3
    InitAudioDevice();
    if (IsAudioDeviceReady()){
        SetMasterVolume(1.0f);
    } else {
        printf("ERROR : Audio device not ready");
        return -1;
    }


    //charger des textures (c'est pas comme ça qu'on va faire mais pg)
    Texture2D BG_TEXTURE;
    Texture2D TILEMAP;
    BG_TEXTURE = LoadTexture("../assets/imgs/REALBG.png");
    TILEMAP = LoadTexture("../assets/imgs/secondtilemap60.png");
    Font DEBUG_FONT;
    DEBUG_FONT = LoadFontEx("../assets/fonts/maple-mono/desktop/MapleMono[wght].ttf", 50, NULL, 0);

    //test :3
    char teeest[] = "../assets/imgs/secondtilemap60.png";
    char* jaj = &teeest[0];
    GameLoadTilemap(GAME_TILEMAP, jaj);

    //couleurs :3
    Color myBlue = {100, 150, 255, 255};
    Color otherBlue = {100, 150, 255, 150};
    Color myBlack = {20, 15, 45, 255};
    Color otherBlack = {0, 0, 0, 200};

    //mettre en plein écran :3
    if(!IsWindowFullscreen()){
        ToggleFullscreen();
    }

    //écran truc
    int SCR_WIDTH = GetScreenWidth();
    int SCR_HEIGHT = GetScreenHeight();

    //normalement c'est censé être divisé par 64 mais jsais pas ça marche comme ça...
    //foutre le nous ballons
    float border_thickness = SCR_WIDTH/32.0f;

    const int menu_width = SCR_WIDTH-400;
    const int menu_height = SCR_HEIGHT-200;
    
    //meowmeowmeowmeowmeowmeow
    Player player;
    player.pos = (Vector2){SCR_WIDTH/2, SCR_HEIGHT/2};
    player.direction = (Vector2){1,0};

    //map borders
    Rectangle upperwall = (Rectangle){0, 0, SCR_WIDTH, border_thickness};
    Rectangle lowerwall = (Rectangle){0, SCR_HEIGHT-border_thickness, SCR_WIDTH, border_thickness};
    Rectangle leftwall = (Rectangle){0, 0, border_thickness, SCR_HEIGHT};
    Rectangle rightwall = (Rectangle){SCR_WIDTH-border_thickness, 0, border_thickness, SCR_HEIGHT};

    //screen zone
    Rectangle tilezone = (Rectangle){border_thickness, border_thickness, SCR_WIDTH-border_thickness, SCR_HEIGHT-border_thickness};

    //origin qui sert à jsais pas frr
    Vector2 origin = (Vector2){0, 0};

    //initialiser les carrés :3
    const float tile_side = tilezone.width / COLUMNS;
    Tile tiles[nb_tiles];
    CreateTiles(tilezone, tiles, tile_side);

    //truc de fps et tout là
    float delta_time;
    int FPS;
    int speed = 500;
    int truc;
    int test;


    while(!WindowShouldClose()){

        HideCursor();
        
        //delta time
        delta_time = GetFrameTime();

        //actualiser taille écran
        SCR_WIDTH = GetScreenWidth();
        SCR_HEIGHT = GetScreenHeight();

        //check input
        player.direction.x = ((int)IsKeyDown(KEY_RIGHT) * (int)!(CheckCollisionCircleRec((Vector2){player.pos.x, player.pos.y,}, 20, rightwall))) - ((int)IsKeyDown(KEY_LEFT) * (int)!(CheckCollisionCircleRec((Vector2){player.pos.x, player.pos.y,}, 20, leftwall)));
        player.direction.y = ((int)(IsKeyDown(KEY_DOWN) * (int)!(CheckCollisionCircleRec((Vector2){player.pos.x, player.pos.y,}, 20, lowerwall)))) - ((int)IsKeyDown(KEY_UP) * (int)!(CheckCollisionCircleRec((Vector2){player.pos.x, player.pos.y,}, 20, upperwall)));
        player.direction = Vector2Normalize(player.direction);

        //update position (and check collisions)
        player.pos.x = (player.pos.x + delta_time * speed * player.direction.x) + ((SCR_WIDTH-border_thickness-(player.pos.x+20)) * (int)CheckCollisionCircleRec((Vector2){player.pos.x, player.pos.y,}, 20, rightwall)) + ((border_thickness-(player.pos.x-20)) * (int)CheckCollisionCircleRec((Vector2){player.pos.x, player.pos.y,}, 20, leftwall));
        player.pos.y = (player.pos.y + delta_time * speed * player.direction.y) + ((SCR_HEIGHT-border_thickness-(player.pos.y+20)) * (int)CheckCollisionCircleRec((Vector2){player.pos.x, player.pos.y,}, 20, lowerwall)) + ((border_thickness-(player.pos.y-20)) * (int)CheckCollisionCircleRec((Vector2){player.pos.x, player.pos.y,}, 20, upperwall));
        //mouse things
        player.mousepos = GetMousePosition();

        //display le menu tant qu'on appuies sur échap
        while(IsKeyDown(KEY_ESCAPE)){
            player.inmenu = true;
            ShowCursor();

            BeginDrawing();

            //aficher le fond et le fond du menu
            ClearBackground(myBlue);
            DrawTexturePro(BG_TEXTURE, (Rectangle){0, 0, BG_TEXTURE.width, BG_TEXTURE.height}, (Rectangle){0, 0, SCR_WIDTH, SCR_HEIGHT}, (Vector2){0, 0}, 0.0f, WHITE); 
            DrawRectangle((SCR_WIDTH/2)-(menu_width/2) , (SCR_HEIGHT/2)-(menu_height/2), menu_width, menu_height, otherBlack);
            DrawRectangleRec(upperwall, myBlack);
            DrawRectangleRec(lowerwall, myBlack);
            DrawRectangleRec(leftwall, myBlack);
            DrawRectangleRec(rightwall, myBlack);

            DrawRectangleLinesEx((Rectangle){(SCR_WIDTH/2)-(200), (SCR_HEIGHT/2)-(100), 400, 200}, 1.5, WHITE); 

            EndDrawing();
        }

        //draw
        BeginDrawing();

        //aficher le fond
        ClearBackground(myBlue);
        DrawTexturePro(BG_TEXTURE, (Rectangle){0, 0, BG_TEXTURE.width, BG_TEXTURE.height}, (Rectangle){0, 0, GetScreenWidth(), GetScreenHeight()}, (Vector2){0, 0}, 0.0f, WHITE); 

        //afficher les limites de la map R ti
        DrawRectangleRec(upperwall, myBlack);
        DrawRectangleRec(lowerwall, myBlack);
        DrawRectangleRec(leftwall, myBlack);
        DrawRectangleRec(rightwall, myBlack);

        //afficher les tiles :3
        for (int i = 0; i<nb_tiles-1; i++){
            Rectangle texture_source = (Rectangle){(1 * tile_side), (0 * tile_side), tile_side, tile_side};
            Rectangle texture_tile = (Rectangle){tiles[i].x, tiles[i].y, tiles[i].width, tiles[i].height};
            DrawTexturePro(TILEMAP, texture_source, texture_tile, origin, 0.0f, WHITE); 
        }

        //afficher lipoticha :3
        DrawCircle(player.pos.x, player.pos.y, 20, RED);

        //afficher la souris
        DrawCircle(player.mousepos.x, player.mousepos.y, 30, otherBlue);
        DrawCircle(player.mousepos.x, player.mousepos.y, 10, BLUE);

        //afficher les tiles (debug)
        /*for (int i = 0; i<nb_tiles-1; i++){
            DrawRectangleLinesEx((Rectangle){tiles[i].x, tiles[i].y, tiles[i].width, tiles[i].height}, 1.5, RED);
        }*/

        //debugging

        int test = 479;
        FPS = GetFPS();
        DrawTextEx(DEBUG_FONT, TextFormat("FPS : %d", FPS), (Vector2){10, 10}, 50, 1, RED);
        DrawTextEx(DEBUG_FONT, TextFormat("DELTA_T : %lf", delta_time), (Vector2){10, 50}, 50, 1, RED);
        DrawTextEx(DEBUG_FONT, TextFormat("X : %f Y : %f", player.pos.x, player.pos.y), (Vector2){10, 100}, 50, 1, RED);
        //DrawTextEx(DEBUG_FONT, TextFormat("Tile %d X : %lf Y : %lf WIDTH : %lf HEIGHT : %lf", test, tiles[test].x, tiles[test].y, tiles[test].width, tiles[test].height), (Vector2){10, 150}, 50, 1, RED);
        //DrawTextEx(DEBUG_FONT, TextFormat("NBTILES : %d", ROWS), (Vector2){10, 200}, 50, 1, RED);
        //DrawRectangle(1800, 960, 60, 60, RED);

        EndDrawing();
    }

    //fermer l'audio
    SetMasterVolume(0.0f);
    CloseAudioDevice();

    //décharger les textures, fermer la fenètre
    UnloadTexture(BG_TEXTURE);
    UnloadTexture(TILEMAP);
    UnloadTexture(GAME_TILEMAP);
    CloseWindow();

    return 0;
}