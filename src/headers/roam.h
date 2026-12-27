#ifndef ROAM_HEADER
#define ROAM_HEADER
#include <raylib.h>
#include <raymath.h>
#include "main.h"

#define COLUMNS 31
#define ROWS 17

extern const int nb_tiles;

typedef struct {
    Vector2 pos;
    Vector2 direction;
    Vector2 mousepos;
    bool exists;
    bool inmenu;
    Rectangle rect;
    int tile_x;
    int tile_y;
    int tile;
}Player;

typedef struct {
    float x;
    float y;
    float width;
    float height;
    char type;
} Tile;

void RoamCreateTiles(Rectangle tilezone, Tile tiles[], int tile_side);
void RoamInitCollisionMap(int *map);
void RoamInitPlayer(Player *player, int SCR_WIDTH, int SCR_HEIGHT);

void RoamUpdInputBorders(Player *player, Border *borders);
void RoamUpdPosBorders(Player *player, Border *borders, float speed, float delta_time, int SCR_WIDTH, int SCR_HEIGHT);
void RoamCalcTile(Player *player, Border borders, Tile tiles);

//drawing functions
void RoamDrawBorders(Border *borders, Color color);
void RoamDrawPlayer(Player *player, Color color);


#endif