#include <raylib.h>
#include <raymath.h>
#include <stdio.h>

void GameLoadTilemap(Texture2D *TILEMAP, char *path){
    *TILEMAP = LoadTexture(path);
    printf("Loaded texture from %s\n", path);
}