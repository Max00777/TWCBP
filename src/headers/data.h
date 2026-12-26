#ifndef DATA_HEADER
#define DATA_HEADER

#include <stdio.h>

void ReadFileInt(FILE *file, char *path, int size, int *buf);
void ReadFileStr(FILE *file, char*path, int size);
void WriteFileInt(FILE *file, char *path, int size, int *buf);
void WriteFileStr(FILE *file, char *path, int size);

#endif