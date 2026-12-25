#include <raylib.h>
#include <raymath.h>
#include "raygui.h"
#include <stdio.h>
#include <stdlib.h>
#include "roam.h"

//ouais c'est chelou mais en théorie ça marche
const int nb_tiles = (COLUMNS-1) * (ROWS-1) + 1;

void CreateTiles(Rectangle tilezone, Tile tiles[], int tile_side){
    int index_tiles = 0;
        for (int j = 0; j<ROWS-1; j++){
            for (int i = 0; i<COLUMNS-1; i++){
                tiles[index_tiles] = (Tile){tilezone.x + (i * tile_side), tilezone.y + (j * tile_side), tile_side, tile_side, 'g'};
                //printf("%lf %lf", tiles[i].x, tiles[i].y, tiles[i].width, tiles[i].height);
                index_tiles++;
            }
        }
}