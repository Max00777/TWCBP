#ifndef GAME_HEADER
#define GAME_HEADER

#include "raylib.h"
#include "main.h"
#define INGREDIENT_SIDE 60

typedef struct {
    Vector2 pos;
    Rectangle rect;
    float speed;
    int type;
    int stat;
    int index;
} Ingredient;

void GameLoadTilemap(Texture2D *TILEMAP, char *path);
void GameInitIngredients(Ingredient *ingredients, Rectangle screenzone, MyContext context);

void GameUpdIngredients(Ingredient *ingredients, float delta_time, Rectangle screenzone, MyContext *context);
void GameResetIngredient(Ingredient *ingredients, Rectangle screenzone, MyContext context);
void GameUpdClick(Ingredient *ingredients, Rectangle screenzone, MyContext *context);

void GameDrawIngredients(Ingredient *ingredients, Rectangle screenzone, MyContext context);

#endif