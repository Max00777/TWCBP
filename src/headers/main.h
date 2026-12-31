#ifndef MAIN_HEADER
#define MAIN_HEADER

#include <raylib.h>
#include <raymath.h>

typedef struct {
    float border_thickness;
    Rectangle *rect;
}Border;

typedef struct {
    float max_speed;
    float probability;
    float volume;
    int score;
    int lives;
} MyContext;

void MainInitContext(MyContext *context);

void InitBorders(Border *borders, int SCR_WIDTH, int SCR_HEIGHT);
float farzer(float value);

#endif