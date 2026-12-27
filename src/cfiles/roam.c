#include "raylib.h"
#include "raymath.h"
#include "raygui.h"
#include <stdio.h>
#include <stdlib.h>
#include "main.h"
#include "roam.h"

//ouais c'est chelou mais en théorie ça marche
const int nb_tiles = (COLUMNS-1) * (ROWS-1) + 1;

void RoamCreateTiles(Rectangle tilezone, Tile tiles[], int tile_side){
    int index_tiles = 0;
        for (int j = 0; j<ROWS-1; j++){
            for (int i = 0; i<COLUMNS-1; i++){
                tiles[index_tiles] = (Tile){tilezone.x + (i * tile_side), tilezone.y + (j * tile_side), tile_side, tile_side, 'g'};
                //printf("%lf %lf", tiles[i].x, tiles[i].y, tiles[i].width, tiles[i].height);
                index_tiles++;
            }
        }
}


void RoamInitCollisionMap(int *map){
    for (int i = 0; i<COLUMNS*ROWS; i++){
        map[i] = 1;
    }
}

void RoamInitPlayer(Player *player, int SCR_WIDTH, int SCR_HEIGHT){
    //meowmeowmeowmeowmeowmeow
    player->pos = (Vector2){SCR_WIDTH/2, SCR_HEIGHT/2};
    player->direction = (Vector2){0,0};
    player->rect = (Rectangle){player->pos.x - 30, player->pos.y - 30, 60, 60};
    player->neighbours = malloc(8 * sizeof(int));
}

//update input
void RoamUpdInputBorders(Player *player, Border *borders){
        player->direction.x = ((int)IsKeyDown(KEY_RIGHT) * (int)!(CheckCollisionRecs(player->rect, borders->rect[2]))) - ((int)IsKeyDown(KEY_LEFT)* (int)!(CheckCollisionRecs(player->rect, borders->rect[0])));
        player->direction.y = ((int)IsKeyDown(KEY_DOWN) * (int)!(CheckCollisionRecs(player->rect, borders->rect[3]))) - ((int)IsKeyDown(KEY_UP)* (int)!(CheckCollisionRecs(player->rect, borders->rect[1])));
        player->direction = Vector2Normalize(player->direction);
}

//update position (and check collisions)
void RoamUpdPosBorders(Player *player, Border *borders, float speed, float delta_time, int SCR_WIDTH, int SCR_HEIGHT){
    player->pos.x = (player->pos.x + delta_time * speed * player->direction.x) - (GetCollisionRec(player->rect, borders->rect[2]).width * (int)CheckCollisionRecs(player->rect, borders->rect[2])) + (GetCollisionRec(player->rect, borders->rect[0]).width * (int)CheckCollisionRecs(player->rect, borders->rect[0]));
    player->pos.y = (player->pos.y + delta_time * speed * player->direction.y) - (GetCollisionRec(player->rect, borders->rect[3]).height * (int)CheckCollisionRecs(player->rect, borders->rect[3])) + (GetCollisionRec(player->rect, borders->rect[0]).height * (int)CheckCollisionRecs(player->rect, borders->rect[1]));
    player->rect.x  = player->pos.x - player->rect.width/2;
    player->rect.y = player->pos.y - player->rect.height/2;

    /*player->pos.x = (int)player->pos.x;
    player->pos.y = (int)player->pos.y;
    player->rect.x = (int)player->rect.x;
    player->rect.y = (int)player->rect.y;*/
}

/*void RoamUpdRenderPlayer(Player player, RenderPlayer *rplayer){
    rplayer->rect = (Rectangle)player.rect;
    rplayer->pos = (Vector2)player.pos;
}*/

void RoamCalcTile(Player *player, float border_thickness, float tile_side){
    player->tile_x = (int)((player->pos.x - border_thickness) / tile_side);
    player->tile_y = (int)((player->pos.y - border_thickness) / tile_side);
    //player->tile = (int)(player->tile_y * (COLUMNS-1) + player->tile_x);
}

void RoamGetNeighbourTiles(Player *player){
    player->neighbours[0] = ((player->tile_y) - 1 * (COLUMNS - 1)) + player->tile_x - 1;
    player->neighbours[1] = ((player->tile_y) - 1 * (COLUMNS - 1)) + player->tile_x;
    player->neighbours[2] = ((player->tile_y) - 1 * (COLUMNS - 1)) + player->tile_x + 1;
    player->neighbours[3] = (player->tile_y * (COLUMNS - 1)) + player->tile_x - 1;
    player->neighbours[4] = (player->tile_y * (COLUMNS - 1)) + player->tile_x + 1;
    player->neighbours[5] = ((player->tile_y + 1)* (COLUMNS - 1)) + player->tile_x - 1;
    player->neighbours[6] = ((player->tile_y + 1)* (COLUMNS - 1)) + player->tile_x;
    player->neighbours[7] = ((player->tile_y + 1)* (COLUMNS - 1)) + player->tile_x + 1;
}

//drawing functions
void RoamDrawBorders(Border *borders, Color color){
    for (int i = 0; i<4; i++){
        DrawRectangleRec(borders->rect[i], color);
    }
}

void RoamDrawPlayer(Player player, Color color){
    DrawRectangleRec(player.rect, color);
    DrawPixelV(player.pos, WHITE);
}

void RoamClosePlayer(Player *player){
    free(player->neighbours);
}

// (player->pos.x + delta_time * speed * player->direction.x) + ((SCR_WIDTH-borders->border_thickness-(player->pos.x)) * (int)CheckCollisionRecs(player->rect, borders->rect[2])) + ((borders->border_thickness-(player->pos.x)) * (int)CheckCollisionRecs(player->rect, borders->rect[0]));
// (player->pos.y + delta_time * speed * player->direction.y) + ((SCR_HEIGHT-borders->border_thickness-(player->pos.y)) * (int)CheckCollisionRecs(player->rect, borders->rect[3])) + ((borders->border_thickness-(player->pos.y)) * (int)CheckCollisionRecs(player->rect, borders->rect[1]));
