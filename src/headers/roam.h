#ifndef ROAM_HEADER
#define ROAM_HEADER
#include <raylib.h>
#include <raymath.h>

#define COLUMNS 31
#define ROWS 17

extern const int nb_tiles;

typedef struct {
    Vector2 pos;
    Vector2 direction;
    Vector2 mousepos;
    bool exists;
    bool inmenu;
}Player;

typedef struct {
    float x;
    float y;
    float width;
    float height;
    char type;
} Tile;

void CreateTiles(Rectangle tilezone, Tile tiles[], int tile_side);
#endif