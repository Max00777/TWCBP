#include <raylib.h>
#include <raymath.h>
#define RAYGUI_IMPLEMENTATION
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "main.h"
#include "roam.h"
#include "game.h"
#include "data.h"
#include "gui.h"

void InitBorders(Border *borders, int SCR_WIDTH, int SCR_HEIGHT){
    borders->rect = malloc(4 * sizeof(Rectangle));
    borders->rect[0]  = (Rectangle){0, 0, borders->border_thickness, SCR_HEIGHT};                                     //gauche
    borders->rect[1] = (Rectangle){0, 0, SCR_WIDTH, borders->border_thickness};                                       //haut
    borders->rect[2]  = (Rectangle){SCR_WIDTH-borders->border_thickness, 0, borders->border_thickness, SCR_HEIGHT};    //droite
    borders->rect[3] = (Rectangle){0, SCR_HEIGHT-borders->border_thickness, SCR_WIDTH, borders->border_thickness};     //bas
}

void MainInitContext(MyContext *context){
        context->max_speed = 500;
        context->probability = 8;
        context->volume = 100;
        context->lives = 9;
}

float farzer(float value){
    float signe;
    if(value == 0){
        signe = 0;
    } else {
        signe = value/fabs(value);
    }
    return signe * ceil(fabs(value));
}

void UndoBorders(Border *borders){
    free(borders->rect);
}

int main(){

    int togglegame = 0;
    int closeclicked = 0;

    //couleurs :3
    Color myBlue = (Color){100, 150, 255, 255};
    Color otherBlue = (Color){100, 150, 255, 150};
    Color myBlack = (Color){20, 15, 45, 255};
    Color otherBlack = (Color){0, 0, 0, 200};

    //tailles d'écran
    const int currentm = GetCurrentMonitor();
    const int screen_width = GetMonitorWidth(currentm);
    const int screen_height = GetMonitorHeight(currentm);

    FILE *collisionmapfile;
    char cmap_path[] = "../data/roam/collisionmap.dat";
    FILE *mapfile;
    char map_path[] = "../data/roam/map.dat";

    Music theme;
    theme.looping = true;
    char theme_path[] = "../assets/music/jsp.wav";

    //initialiser fenetre
    InitWindow(screen_width, screen_height, "test");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    //initialiser le son :3
    InitAudioDevice();
    if (IsAudioDeviceReady()){
        SetMasterVolume(5.0f);
    } else {
        printf("ERROR : Audio device not ready");
        return -1;
    }

    //charger musique
    theme = LoadMusicStream(theme_path);

    //charger des textures (c'est pas comme ça qu'on va faire mais pg)
    Texture2D TILEMAP;
    Texture2D SPRITES;
    TILEMAP = LoadTexture("../assets/imgs/roam/secondtilemap60.png");
    SPRITES = LoadTexture("../assets/imgs/roam/sprites.png");
    Font DEBUG_FONT;
    DEBUG_FONT = LoadFontEx("../assets/fonts/maple-mono/desktop/MapleMono[wght].ttf", 50, NULL, 0);

    int *cmap = malloc(nb_tiles * sizeof(int));
    ReadFileInt(collisionmapfile, &cmap_path[0], nb_tiles, &cmap[0]);

    int *map = malloc(nb_tiles * sizeof(int));
    ReadFileInt(mapfile, &map_path[0], nb_tiles, map);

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
    RoamInitPlayer(&player, SCR_WIDTH, SCR_HEIGHT);

    //initialiser les map borders
    Border borders;
    borders.border_thickness = SCR_WIDTH/32.0f;
    //normalement c'est censé être divisé par 64 mais jsais pas ça marche comme ça...
    //foutre le nous ballons

    //la zone ou on va afficher des trucs 
    Rectangle screenzone = (Rectangle){borders.border_thickness, borders.border_thickness, SCR_WIDTH-(borders.border_thickness*2), SCR_HEIGHT-(borders.border_thickness)*2};

    //initialiser les carrés :3
    const float tile_side = screenzone.width / COLUMNS;
    Tile *tiles = malloc(nb_tiles * sizeof(Tile));
    RoamCreateTiles(screenzone, tiles, tile_side);

    //impérativement utiliser après le initmap parce que sinon ça explose jsais pas frr
    InitBorders(&borders, SCR_WIDTH, SCR_HEIGHT);
    const float border_thickness = borders.border_thickness;

    //_____________game init stuff__________________
    MyContext gamecontext;
    MainInitContext(&gamecontext);

    Ingredient ingredients[16];
    GameInitIngredients(&ingredients[0], screenzone, gamecontext);

    //truc de fps et tout là
    float delta_time;
    int FPS;

    PlayMusicStream(theme); 
    SetRandomSeed(time(NULL));

    while(!WindowShouldClose()){

        HideCursor();
        
        //delta time
        delta_time = GetFrameTime();

        //actualiser taille écran
        SCR_WIDTH = GetScreenWidth();
        SCR_HEIGHT = GetScreenHeight();

        UpdateMusicStream(theme);

        //RoamUpdRenderPlayer(player, &rplayer);
        RoamUpdPosBorders(&player, &borders, delta_time, &map[0], &tiles[0]);
        RoamCalcTile(&player, border_thickness, tile_side);
        RoamGetNeighbourTiles(&player);
        RoamUpdInput(&player, &borders, &tiles[0], &cmap[0]);
        RoamUpdSprite(&player);

        //mouse things
        player.mousepos = GetMousePosition();


        //menu loop
        while (IsKeyDown(KEY_ESCAPE)){
            GuiDrawMenu(borders, myBlue, myBlack, &gamecontext, DEBUG_FONT, &closeclicked);

            UpdateMusicStream(theme);
            SetMasterVolume(gamecontext.volume);

            if(closeclicked != 0){
                    //free les trucs alloués
                    UndoBorders(&borders);
                    RoamClosePlayer(&player);
                    free(tiles);
                    free(map);
                    free(cmap);


                    //fermer l'audio
                    SetMasterVolume(0.0f);
                    UnloadMusicStream(theme);
                    CloseAudioDevice();

                    //décharger les textures, fermer la fenètre
                    UnloadFont(DEBUG_FONT);
                    UnloadTexture(TILEMAP);
                    UnloadTexture(SPRITES);
                    //UnloadTexture(GAME_TILEMAP);
                    CloseWindow();

                    return 0;
                }
        }

        if (togglegame == 0 && IsKeyPressed(KEY_E)){
            togglegame = 1;
        }

        //game game loop
        while (togglegame != 0 && !IsKeyPressed(KEY_E)){

            delta_time = GetFrameTime();

            player.mousepos = GetMousePosition();

            GameUpdIngredients(ingredients, delta_time, screenzone, &gamecontext);
            GameUpdClick(ingredients, screenzone, &gamecontext);

            BeginDrawing();

            ClearBackground(myBlue);
            RoamDrawBorders(&borders, myBlack);

            DrawCircle(player.mousepos.x, player.mousepos.y, 30, otherBlue);
            DrawCircle(player.mousepos.x, player.mousepos.y, 10, BLUE);


            GameDrawIngredients(&ingredients[0], screenzone, gamecontext);

            EndDrawing();

            UpdateMusicStream(theme);

            while (IsKeyDown(KEY_ESCAPE)){
                GuiDrawMenu(borders, myBlue, myBlack, &gamecontext, DEBUG_FONT, &closeclicked);

                UpdateMusicStream(theme);
                SetMasterVolume(gamecontext.volume);

                if(closeclicked != 0){
                    //free les trucs alloués
                    UndoBorders(&borders);
                    RoamClosePlayer(&player);
                    free(tiles);
                    free(map);
                    free(cmap);


                    //fermer l'audio
                    SetMasterVolume(0.0f);
                    UnloadMusicStream(theme);
                    CloseAudioDevice();

                    //décharger les textures, fermer la fenètre
                    UnloadFont(DEBUG_FONT);
                    UnloadTexture(TILEMAP);
                    UnloadTexture(SPRITES);
                    //UnloadTexture(GAME_TILEMAP);
                    CloseWindow();

                    return 0;
                }
            }

            if (IsKeyPressed(KEY_E)){
                togglegame = 0;
            }

            FPS = GetFPS();
            DrawTextEx(DEBUG_FONT, TextFormat("FPS : %d", FPS), (Vector2){10, 10}, 50, 1, RED);
            DrawTextEx(DEBUG_FONT, TextFormat("DELTA_T : %lf", delta_time), (Vector2){10, 50}, 50, 1, RED);
            DrawTextEx(DEBUG_FONT, TextFormat("X : %f Y : %f", player.pos.x, player.pos.y), (Vector2){10, 100}, 50, 1, RED);
            DrawTextEx(DEBUG_FONT, TextFormat("Tile : %d X : %d Y : %d", player.tile, player.tile_x, player.tile_y), (Vector2){10, 150}, 50, 1, RED);
            DrawTextEx(DEBUG_FONT, TextFormat("SCORE : %d LIVES : %d", gamecontext.score, gamecontext.lives), (Vector2){10, 250}, 50, 1, RED);
            for (int i = 0; i<8; i++){
                DrawTextEx(DEBUG_FONT, TextFormat("%d", player.neighbours[i]), (Vector2){10 * (10 * i), 200}, 50, 1, RED);
            }

            if (WindowShouldClose()){
                //free les trucs alloués
                UndoBorders(&borders);
                RoamClosePlayer(&player);
                free(tiles);
                free(map);
                free(cmap);


                //fermer l'audio
                SetMasterVolume(0.0f);
                UnloadMusicStream(theme);
                CloseAudioDevice();

                //décharger les textures, fermer la fenètre
                UnloadFont(DEBUG_FONT);
                UnloadTexture(TILEMAP);
                UnloadTexture(SPRITES);
                //UnloadTexture(GAME_TILEMAP);
                CloseWindow();

                return 0;
            }
        }

        //draw
        BeginDrawing();

        //aficher le fond
        ClearBackground(myBlue);

        //afficher les limites de la map :3
        RoamDrawBorders(&borders, myBlack);

        //afficher les tiles :3
        RoamDrawTiles(&tiles[0], TILEMAP, &map[0]);

        //afficher lipoticha :3
        RoamDrawPlayer(player, SPRITES);

        //afficher la souris
        DrawCircle(player.mousepos.x, player.mousepos.y, 30, otherBlue);
        DrawCircle(player.mousepos.x, player.mousepos.y, 10, BLUE);

        //afficher les tiles (debug)
        /*for (int i = 0; i<nb_tiles; i++){
            DrawRectangleLinesEx((Rectangle){tiles[i].x, tiles[i].y, tiles[i].width, tiles[i].height}, 1.5, RED);
        }
        DrawRectangleLinesEx(screenzone, 1.5, RED);*/
        //debugging

        //int test = 479;
        FPS = GetFPS();
        DrawTextEx(DEBUG_FONT, TextFormat("FPS : %d", FPS), (Vector2){10, 10}, 50, 1, RED);
        DrawTextEx(DEBUG_FONT, TextFormat("DELTA_T : %lf", delta_time), (Vector2){10, 50}, 50, 1, RED);
        DrawTextEx(DEBUG_FONT, TextFormat("X : %f Y : %f", player.pos.x, player.pos.y), (Vector2){10, 100}, 50, 1, RED);
        DrawTextEx(DEBUG_FONT, TextFormat("Tile : %d X : %d Y : %d", player.tile, player.tile_x, player.tile_y), (Vector2){10, 150}, 50, 1, RED);
        DrawTextEx(DEBUG_FONT, TextFormat("SCORE : %d LIVES : %d", gamecontext.score, gamecontext.lives), (Vector2){10, 250}, 50, 1, RED);
        for (int i = 0; i<8; i++){
            DrawTextEx(DEBUG_FONT, TextFormat("%d", player.neighbours[i]), (Vector2){10 * (10 * i), 200}, 50, 1, RED);
        }

        EndDrawing();
    }

    //free les trucs alloués
    UndoBorders(&borders);
    RoamClosePlayer(&player);
    free(tiles);
    free(map);
    free(cmap);

    
    //fermer l'audio
    SetMasterVolume(0.0f);
    UnloadMusicStream(theme);
    CloseAudioDevice();

    //décharger les textures, fermer la fenètre
    UnloadFont(DEBUG_FONT);
    UnloadTexture(TILEMAP);
    UnloadTexture(SPRITES);
    //UnloadTexture(GAME_TILEMAP);
    CloseWindow();

    return 0;
}