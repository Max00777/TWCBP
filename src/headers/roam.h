#ifndef ROAM_HEADER
#define ROAM_HEADER
#include <raylib.h>
#include <raymath.h>
#include "main.h"

#define COLUMNS 31
#define ROWS 17

extern const int nb_tiles;

typedef struct {
    float x;
    float y;
    float width;
    float height;
    char type;
} Tile;

typedef struct {
    Vector2 pos;
    Vector2 direction;
    Vector2 mousepos;
    bool exists;
    bool inmenu;
    Rectangle rect;
    int tile_x;
    int tile_y;
    int *neighbours;
}Player;

typedef struct {
    Rectangle rect;
    Vector2 pos;
}RenderPlayer;

void RoamCreateTiles(Rectangle tilezone, Tile tiles[], int tile_side);
void RoamInitCollisionMap(int *map);
void RoamInitPlayer(Player *player, int SCR_WIDTH, int SCR_HEIGHT);

//void RoamUpdRenderPlayer(Player player, RenderPlayer *rplayer);
void RoamUpdInputBorders(Player *player, Border *borders);
void RoamUpdPosBorders(Player *player, Border *borders, float speed, float delta_time, int SCR_WIDTH, int SCR_HEIGHT);
void RoamCalcTile(Player *player, float border_thickness, float tile_side);
void RoamGetNeighbourTiles(Player *player);

//drawing functions
void RoamDrawBorders(Border *borders, Color color);
void RoamDrawPlayer(Player player, Color color);

void RoamClosePlayer(Player *player);


#endif