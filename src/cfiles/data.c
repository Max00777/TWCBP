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