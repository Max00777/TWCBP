#include <raylib.h>
#include <raymath.h>
#include "raygui.h"
#include <stdio.h>
#include <stdlib.h>
#include "main.h"
#include "roam.h"
#include "game.h"
#include "data.h"

void InitBorders(Border *borders, int SCR_WIDTH, int SCR_HEIGHT){
    borders->rect = malloc(4 * sizeof(Rectangle));
    borders->rect[0]  = (Rectangle){0, 0, borders->border_thickness, SCR_HEIGHT};                                     //gauche
    borders->rect[1] = (Rectangle){0, 0, SCR_WIDTH, borders->border_thickness};                                       //haut
    borders->rect[2]  = (Rectangle){SCR_WIDTH-borders->border_thickness, 0, borders->border_thickness, SCR_HEIGHT};    //droite
    borders->rect[3] = (Rectangle){0, SCR_HEIGHT-borders->border_thickness, SCR_WIDTH, borders->border_thickness};     //bas
}

void UndoBorders(Border *borders){
    free(borders->rect);
}

int main(){
    //couleurs :3
    Color myBlue = {100, 150, 255, 255};
    Color otherBlue = {100, 150, 255, 150};
    Color myBlack = {20, 15, 45, 255};
    Color otherBlack = {0, 0, 0, 200};

    //tailles d'écran
    const int currentm = GetCurrentMonitor();
    const int screen_width = GetMonitorWidth(currentm);
    const int screen_height = GetMonitorHeight(currentm);

    // FILE *collisionmapfile;
    // char cmap_path[] = "../data/roam/collisionmap.dat";
    FILE *mapfile;
    char map_path[] = "../data/roam/map.dat";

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

    //read test
    /*int buf[527];
    ReadFileInt(collisionmapfile, &cmap_path[0], 527, &buf[0]);*/

    //write test
    /*int buf[527];
    for (int i = 0; i<527; i++){
        buf[i] = 1;
    }
    WriteFileInt(collisionmapfile, &cmap_path[0], 527, &buf[0]);*/

    int buf[527];
    //WriteFileInt(mapfile, &map_path[0], 527, buf);
    ReadFileInt(mapfile, &map_path[0], 527, buf);

    //mettre en plein écran :3
    if(!IsWindowFullscreen()){
        ToggleFullscreen();
    }

    //écran truc
    int SCR_WIDTH = GetScreenWidth();
    int SCR_HEIGHT = GetScreenHeight();

    const int menu_width = SCR_WIDTH-400;
    const int menu_height = SCR_HEIGHT-200;

    //initialiser le joueur
    Player player;
    //RenderPlayer rplayer;
    RoamInitPlayer(&player, SCR_WIDTH, SCR_HEIGHT);
    //RoamUpdRenderPlayer(player, &rplayer);

    //initialiser les map borders
    Border borders;
    borders.border_thickness = SCR_WIDTH/32.0f;
    //normalement c'est censé être divisé par 64 mais jsais pas ça marche comme ça...
    //foutre le nous ballons

    //la zone ou on va afficher des trucs 
    Rectangle screenzone = (Rectangle){borders.border_thickness, borders.border_thickness, SCR_WIDTH-borders.border_thickness, SCR_HEIGHT-borders.border_thickness};
    //origin qui sert à jsais pas frr
    Vector2 origin = (Vector2){0, 0};

    //initialiser les carrés :3
    const float tile_side = screenzone.width / COLUMNS;
    Tile tiles[nb_tiles];
    RoamCreateTiles(screenzone, tiles, tile_side);
    int collisionmap[ROWS*COLUMNS];
    RoamInitCollisionMap(&collisionmap[0]);

    //impérativement utiliser après le initmap parce que sinon ça explose jsais pas frr
    InitBorders(&borders, SCR_WIDTH, SCR_HEIGHT);
    const float border_thickness = borders.border_thickness;

    //truc de fps et tout là
    float delta_time;
    int FPS;
    float speed = 500;
    //int truc;
    //int test;


    while(!WindowShouldClose()){

        HideCursor();
        
        //delta time
        delta_time = GetFrameTime();

        //actualiser taille écran
        SCR_WIDTH = GetScreenWidth();
        SCR_HEIGHT = GetScreenHeight();

        //InitBorders(&borders, SCR_WIDTH, SCR_HEIGHT);

        //RoamUpdRenderPlayer(player, &rplayer);
        RoamUpdInputBorders(&player, &borders);
        RoamUpdPosBorders(&player, &borders, speed, delta_time, SCR_WIDTH, SCR_HEIGHT);
        RoamCalcTile(&player, border_thickness, tile_side);
        RoamGetNeighbourTiles(&player);

        //mouse things
        player.mousepos = GetMousePosition();

        //draw
        BeginDrawing();

        //aficher le fond
        ClearBackground(myBlue);
        DrawTexturePro(BG_TEXTURE, (Rectangle){0, 0, BG_TEXTURE.width, BG_TEXTURE.height}, (Rectangle){0, 0, GetScreenWidth(), GetScreenHeight()}, (Vector2){0, 0}, 0.0f, WHITE); 

        //afficher les limites de la map :3
        RoamDrawBorders(&borders, myBlack);

        //afficher les tiles :3
        for (int i = 0; i<nb_tiles-1; i++){
            Rectangle texture_source = (Rectangle){(1 * tile_side), (0 * tile_side), tile_side, tile_side};
            Rectangle texture_tile = (Rectangle){tiles[i].x, tiles[i].y, tiles[i].width, tiles[i].height};
            DrawTexturePro(TILEMAP, texture_source, texture_tile, origin, 0.0f, WHITE); 
        }

        //afficher lipoticha :3
        RoamDrawPlayer(player, RED);

        //afficher la souris
        DrawCircle(player.mousepos.x, player.mousepos.y, 30, otherBlue);
        DrawCircle(player.mousepos.x, player.mousepos.y, 10, BLUE);

        //afficher les tiles (debug)
        /*for (int i = 0; i<nb_tiles-1; i++){
            DrawRectangleLinesEx((Rectangle){tiles[i].x, tiles[i].y, tiles[i].width, tiles[i].height}, 1.5, RED);
        }*/

        //debugging

        //int test = 479;
        FPS = GetFPS();
        DrawTextEx(DEBUG_FONT, TextFormat("FPS : %d", FPS), (Vector2){10, 10}, 50, 1, RED);
        DrawTextEx(DEBUG_FONT, TextFormat("DELTA_T : %lf", delta_time), (Vector2){10, 50}, 50, 1, RED);
        DrawTextEx(DEBUG_FONT, TextFormat("X : %f Y : %f", player.pos.x, player.pos.y), (Vector2){10, 100}, 50, 1, RED);
        DrawTextEx(DEBUG_FONT, TextFormat("Tile X : %d Y : %d", player.tile_x, player.tile_y), (Vector2){10, 150}, 50, 1, RED);
        //DrawTextEx(DEBUG_FONT, TextFormat("NBTILES : %d", ROWS), (Vector2){10, 200}, 50, 1, RED);
        //DrawRectangle(1800, 960, 60, 60, RED);

        EndDrawing();
    }

    //free les trucs alloués
    UndoBorders(&borders);
    RoamClosePlayer(&player);

    //fermer l'audio
    SetMasterVolume(0.0f);
    CloseAudioDevice();

    //décharger les textures, fermer la fenètre
    UnloadFont(DEBUG_FONT);
    UnloadTexture(BG_TEXTURE);
    UnloadTexture(TILEMAP);
    UnloadTexture(GAME_TILEMAP);
    CloseWindow();

    return 0;
}