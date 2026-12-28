#ifndef ROAM_HEADER
#define ROAM_HEADER
#include <raylib.h>
#include <raymath.h>
#include "main.h"

#define COLUMNS 30
#define ROWS 16

extern const int nb_tiles;

typedef struct {
    float x;
    float y;
    float width;
    float height;
} Tile;

typedef struct {
    Vector2 pos;
    Vector2 direction;
    Vector2 spritedir;
    Vector2 mousepos;
    bool exists;
    bool inmenu;
    Rectangle rect;
    int tile_x;
    int tile_y;
    int tile;
    int *neighbours;
    int animnum;
}Player;

typedef struct {
    Rectangle rect;
    Vector2 pos;
}RenderPlayer;

void RoamCreateTiles(Rectangle tilezone, Tile tiles[], int tile_side);
void RoamInitCollisionMap(int *map);
void RoamInitPlayer(Player *player, int SCR_WIDTH, int SCR_HEIGHT);

//void RoamUpdRenderPlayer(Player player, RenderPlayer *rplayer);
void RoamUpdInput(Player *player, Border *borders, Tile *tiles, int *cmap);
void RoamUpdPosBorders(Player *player, Border *borders, float speed, float delta_time, int SCR_WIDTH, int SCR_HEIGHT);
void RoamCalcTile(Player *player, float border_thickness, float tile_side);
void RoamGetNeighbourTiles(Player *player);
void RoamUpdSprite(Player *player);

//drawing functions
void RoamDrawBorders(Border *borders, Color color);
void RoamDrawPlayer(Player player, Texture2D sprites);
void RoamDrawTiles(Tile *tiles, Texture2D TILEMAP, int *map);

void RoamClosePlayer(Player *player);


#endif