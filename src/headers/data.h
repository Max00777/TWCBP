#ifndef DATA_HEADER
#define DATA_HEADER

#include <stdio.h>

void ReadFileInt(FILE *file, char *path, int size, int *buf);
void WriteFileInt(FILE *file, char *path, int size, int *buf);

#endif