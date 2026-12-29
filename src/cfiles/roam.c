#include "raylib.h"
#include "raymath.h"
#include "raygui.h"
#include <stdio.h>
#include <stdlib.h>
#include "main.h"
#include "roam.h"

//ouais c'est chelou mais en théorie ça marche
const int nb_tiles = COLUMNS * ROWS;

void RoamCreateTiles(Rectangle tilezone, Tile tiles[], int tile_side){
    int index_tiles = 0;
        for (int j = 0; j<ROWS; j++){
            for (int i = 0; i<COLUMNS; i++){
                tiles[index_tiles] = (Tile){tilezone.x + (i * tile_side), tilezone.y + (j * tile_side), tile_side, tile_side};
                //printf("%lf %lf %lf %lf \n", tiles[i].x, tiles[i].y, tiles[i].width, tiles[i].height);
                //printf("%d \n", index_tiles);
                index_tiles++;
            }
        }
}


void RoamInitCollisionMap(int *map){
    for (int i = 0; i<nb_tiles; i++){
        map[i] = 1;
    }
}

void RoamInitPlayer(Player *player, int SCR_WIDTH, int SCR_HEIGHT){
    //meowmeowmeowmeowmeowmeow
    player->pos = (Vector2){SCR_WIDTH/2, SCR_HEIGHT/2};
    player->direction = (Vector2){0,0};
    player->spritedir = (Vector2){0,0};
    player->rect = (Rectangle){player->pos.x - 30, player->pos.y - 30, 60, 60};
    player->neighbours = malloc(8 * sizeof(int));
    player->speed = 500;
}

//update input
void RoamUpdInput(Player *player, Border *borders, Tile *tiles, int *cmap){
        Rectangle truc[8];
        for (int i = 0; i<8; i++){ 
            truc[i] = (Rectangle){tiles[player->neighbours[i]].x, tiles[player->neighbours[i]].y, tiles[player->neighbours[i]].width, tiles[player->neighbours[i]].height};
        }

        player->direction.x = ((int)IsKeyDown(KEY_RIGHT) * (int)!(CheckCollisionRecs(player->rect, borders->rect[2])) * (1 - ((int)(CheckCollisionRecs(player->rect, truc[4])) * cmap[player->neighbours[4]]))
        - ((int)IsKeyDown(KEY_LEFT) * (1 - ((int)(CheckCollisionRecs(player->rect, truc[3])) * cmap[player->neighbours[3]]))));

        player->direction.y = ((int)IsKeyDown(KEY_DOWN) * (int)!(CheckCollisionRecs(player->rect, borders->rect[3])) * (1 - ((int)(CheckCollisionRecs(player->rect, truc[6])) * cmap[player->neighbours[6]])))
        - ((int)IsKeyDown(KEY_UP)* (int)!(CheckCollisionRecs(player->rect, borders->rect[1])) * (1 - ((int)(CheckCollisionRecs(player->rect, truc[1])) * cmap[player->neighbours[1]])));
        
        player->direction = Vector2Normalize(player->direction);
}

//* (int)!(CheckCollisionRecs(player->rect, borders->rect[0]))

void RoamUpdSprite(Player *player){
    player->spritedir = (Vector2){farzer(player->direction.x), farzer(player->direction.y)};
    player->animnum = 5 + ((int)player->spritedir.y * 3) + (int)player->spritedir.x;
}

//update position (and check collisions)
void RoamUpdPosBorders(Player *player, Border *borders, float delta_time, int *cmap, Tile *tiles){
    //Rectangle none = (Rectangle){0, 0, 0, 0};
    
    //Rectangle truc[8];

    /*truc[0] = (Rectangle){tiles[player->neighbours[0]].x, tiles[player->neighbours[0]].y, tiles[player->neighbours[0]].width, tiles[player->neighbours[0]].height};
    truc[1] = (Rectangle){tiles[player->neighbours[1]].x, tiles[player->neighbours[1]].y, tiles[player->neighbours[1]].width, tiles[player->neighbours[1]].height};
    truc[2] = (Rectangle){tiles[player->neighbours[2]].x, tiles[player->neighbours[2]].y, tiles[player->neighbours[2]].width, tiles[player->neighbours[2]].height};
    truc[3] = (Rectangle){tiles[player->neighbours[3]].x, tiles[player->neighbours[3]].y, tiles[player->neighbours[3]].width, tiles[player->neighbours[3]].height};
    truc[4] = (Rectangle){tiles[player->neighbours[4]].x, tiles[player->neighbours[4]].y, tiles[player->neighbours[4]].width, tiles[player->neighbours[4]].height};
    truc[5] = (Rectangle){tiles[player->neighbours[5]].x, tiles[player->neighbours[5]].y, tiles[player->neighbours[5]].width, tiles[player->neighbours[5]].height};
    truc[6] = (Rectangle){tiles[player->neighbours[6]].x, tiles[player->neighbours[6]].y, tiles[player->neighbours[6]].width, tiles[player->neighbours[6]].height};
    truc[7] = (Rectangle){tiles[player->neighbours[7]].x, tiles[player->neighbours[7]].y, tiles[player->neighbours[7]].width, tiles[player->neighbours[7]].height};*/
    

    //Vector2 cols[4];
    //cols[0] = (Vector2){GetCollisionRec(player->rect, truc[1]).width, GetCollisionRec(player->rect, truc[1]).height};
    /*cols[1] = (Rectangle)GetCollisionRec(player->rect, truc[3]);
    cols[2] = (Rectangle)GetCollisionRec(player->rect, truc[4]);
    cols[3] = (Rectangle)GetCollisionRec(player->rect, truc[6]);*/
    

    player->pos.x = (player->pos.x + delta_time * player->speed * player->direction.x) - (GetCollisionRec(player->rect, borders->rect[2]).width * (int)CheckCollisionRecs(player->rect, borders->rect[2])) + (GetCollisionRec(player->rect, borders->rect[0]).width * (int)CheckCollisionRecs(player->rect, borders->rect[0]));
    player->pos.y = (player->pos.y + delta_time * player->speed * player->direction.y) - (GetCollisionRec(player->rect, borders->rect[3]).height * (int)CheckCollisionRecs(player->rect, borders->rect[3])) + (GetCollisionRec(player->rect, borders->rect[0]).height * (int)CheckCollisionRecs(player->rect, borders->rect[1]));
    player->rect.x  = player->pos.x - player->rect.width/2;
    player->rect.y = player->pos.y - player->rect.height/2;

    //printf("%lf %lf %lf %lf \n", tiles[player->neighbours[1]].x, tiles[player->neighbours[1]].y, tiles[player->neighbours[1]].width, tiles[player->neighbours[1]].height);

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
    player->tile = (int)(player->tile_y * (COLUMNS) + player->tile_x);
}

void RoamGetNeighbourTiles(Player *player){
    player->neighbours[0] = (int)((player->tile_y - 1) * (COLUMNS) + player->tile_x - 1);
    player->neighbours[1] = (int)((player->tile_y - 1) * (COLUMNS) + player->tile_x);
    player->neighbours[2] = (int)((player->tile_y - 1) * (COLUMNS) + player->tile_x + 1);
    player->neighbours[3] = (int)(player->tile_y * (COLUMNS) + player->tile_x - 1);
    player->neighbours[4] = (int)(player->tile_y * (COLUMNS) + player->tile_x + 1);
    player->neighbours[5] = (int)((player->tile_y + 1) * (COLUMNS) + player->tile_x - 1);
    player->neighbours[6] = (int)((player->tile_y + 1) * (COLUMNS) + player->tile_x);
    player->neighbours[7] = (int)((player->tile_y + 1) * (COLUMNS) + player->tile_x + 1);
    for (int i = 0; i<8; i++){
        if(player->neighbours[i]<0 || player->neighbours[i]>479){
            player->neighbours[i] = player->tile;
        }
    }
}

//drawing functions
void RoamDrawBorders(Border *borders, Color color){
    for (int i = 0; i<4; i++){
        DrawRectangleRec(borders->rect[i], color);
    }
}

void RoamDrawPlayer(Player player, Texture2D sprites){
    float tile_width = 60.0f;
    Rectangle texture_source;
    
    texture_source = (Rectangle){(((player.animnum - 1) % 3) * tile_width), (((player.animnum - 1) / 3)* tile_width), tile_width, tile_width};

    DrawTexturePro(sprites, texture_source, player.rect, (Vector2){0, 0}, 0.0f, WHITE);

    //debug
    //DrawRectangleRec(player.rect, RED);
    DrawPixelV(player.pos, WHITE);
}

void RoamDrawTiles(Tile *tiles, Texture2D TILEMAP, int *map){
    //origin qui sert à jsais pas frr
    Vector2 origin = (Vector2){0, 0};

    int width = 60;

    int x;
    int y;

    for (int i = 0; i<nb_tiles; i++){
        x = map[i] % width;
        y = map[i] / width;
        Rectangle texture_source = (Rectangle){(x * tiles[i].width), (y * tiles[i].width), tiles[i].width, tiles[i].width};
        Rectangle texture_tile = (Rectangle){tiles[i].x, tiles[i].y, tiles[i].width, tiles[i].height};
        DrawTexturePro(TILEMAP, texture_source, texture_tile, origin, 0.0f, WHITE); 
    }
}

void RoamClosePlayer(Player *player){
    free(player->neighbours);
}

// (player->pos.x + delta_time * speed * player->direction.x) + ((SCR_WIDTH-borders->border_thickness-(player->pos.x)) * (int)CheckCollisionRecs(player->rect, borders->rect[2])) + ((borders->border_thickness-(player->pos.x)) * (int)CheckCollisionRecs(player->rect, borders->rect[0]));
// (player->pos.y + delta_time * speed * player->direction.y) + ((SCR_HEIGHT-borders->border_thickness-(player->pos.y)) * (int)CheckCollisionRecs(player->rect, borders->rect[3])) + ((borders->border_thickness-(player->pos.y)) * (int)CheckCollisionRecs(player->rect, borders->rect[1]));
