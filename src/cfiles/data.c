#include "raylib.h"
#include "raymath.h"
#include "raygui.h"
#include <stdio.h>
#include <stdlib.h>
#include "main.h"
#include "data.h"

void ReadFileInt(FILE *file, char *path, int size, int *buf){
    file = fopen(path, "rb");

    fread(buf, sizeof(int), size, file);

    //debug
    /*for (int i = 0; i<size; i++){
        printf("INT : %d IS : %d\n", i, buf[i]);
    }*/

    fclose(file);
}

void WriteFileInt(FILE *file, char *path, int size, int *buf){
    file = fopen(path, "wb");

    fwrite(buf, sizeof(int), size, file);

    fclose(file);
}

    /*int buf[nb_tiles];
    for (int i = 0; i<nb_tiles; i++){
        buf[i] = 0;
    }
    buf[226] = 1;
    WriteFileInt(collisionmapfile, &cmap_path[0], nb_tiles, &buf[0]);*/

    /*int buf[nb_tiles];
    for (int i = 0; i<nb_tiles; i++){
        buf[i] = 1;
    }
    buf[226] = 2;
    WriteFileInt(mapfile, &map_path[0], nb_tiles, buf);*/