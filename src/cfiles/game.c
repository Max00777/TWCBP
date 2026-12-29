#include "raylib.h"
#include "raymath.h"
#include <stdio.h>
#include "game.h"

void GameLoadTilemap(Texture2D *TILEMAP, char *path){
    *TILEMAP = LoadTexture(path);
    printf("Loaded texture from %s\n", path);
}

void GameInitIngredients(Ingredient *ingredients, Rectangle screenzone){
    Rectangle gamezone = (Rectangle){(screenzone.width + 60 - 960) / 2, screenzone.y, 960, screenzone.height};

    for (int i = 0; i<16; i++){
        ingredients[i].pos = (Vector2){gamezone.x + (INGREDIENT_SIDE / 2) + (INGREDIENT_SIDE * i) - GetRandomValue(-120, 120), gamezone.y};
        ingredients[i].rect = (Rectangle){gamezone.x + INGREDIENT_SIDE * i, gamezone.y, INGREDIENT_SIDE, INGREDIENT_SIDE};
        ingredients[i].speed = GetRandomValue(50, 500);
        ingredients[i].index = i;

        //pour pas que ça dépasse trop
        while (ingredients[i].pos.x<(gamezone.x - 10) || ingredients[i].pos.x>(gamezone.x + gamezone.width + 10)){
            ingredients[i].pos = (Vector2){gamezone.x + (INGREDIENT_SIDE / 2) + (INGREDIENT_SIDE * i) - GetRandomValue(-60, 60), gamezone.y};
            ingredients[i].rect = (Rectangle){gamezone.x + INGREDIENT_SIDE * i, gamezone.y, INGREDIENT_SIDE, INGREDIENT_SIDE};
        }

        //debug
        printf("%lf %lf \n", ingredients[i].pos.x, ingredients[i].pos.y);
        printf("%lf %lf %lf %lf \n", ingredients[i].rect.x, ingredients[i].rect.y, ingredients[i].rect.width, ingredients[i].rect.height);
    }
}

void GameResetIngredient(Ingredient *ingredients, Rectangle screenzone){
    Rectangle gamezone = (Rectangle){(screenzone.width + 60 - 960) / 2, screenzone.y, 960, screenzone.height};

    ingredients->pos = (Vector2){gamezone.x + (INGREDIENT_SIDE / 2) + (INGREDIENT_SIDE * ingredients->index) - GetRandomValue(-120, 120), gamezone.y};
    ingredients->rect = (Rectangle){gamezone.x + INGREDIENT_SIDE * ingredients->index, gamezone.y, INGREDIENT_SIDE, INGREDIENT_SIDE};
    ingredients->speed = GetRandomValue(50, 500);
    //pour pas que ça dépasse trop
    while (ingredients->pos.x<(gamezone.x - 10) || ingredients->pos.x>(gamezone.x + gamezone.width + 10)){
        ingredients->pos = (Vector2){gamezone.x + (INGREDIENT_SIDE / 2) + (INGREDIENT_SIDE * ingredients->index) - GetRandomValue(-60, 60), gamezone.y};
        ingredients->rect = (Rectangle){gamezone.x + INGREDIENT_SIDE * ingredients->index, gamezone.y, INGREDIENT_SIDE, INGREDIENT_SIDE};
    }
}

void GameUpdIngredients(Ingredient *ingredients, float delta_time, Rectangle screenzone){
    for(int i = 0; i<16; i++){
        ingredients[i].pos.y += delta_time * ingredients[i].speed;
        ingredients[i].rect = (Rectangle){ingredients[i].pos.x - (ingredients[i].rect.width / 2), ingredients[i].pos.y - (ingredients[i].rect.height / 2), ingredients[i].rect.width, ingredients[i].rect.height};

        if(ingredients[i].pos.y > screenzone.y + screenzone.height){
            GameResetIngredient(&ingredients[i], screenzone);
        }

        printf("%lf %lf \n", ingredients[i].pos.x, ingredients[i].pos.y);
        printf("%lf %lf %lf %lf \n", ingredients[i].rect.x, ingredients[i].rect.y, ingredients[i].rect.width, ingredients[i].rect.height);
    }

}

void GameUpdClick(Ingredient *ingredients){
    Vector2 cursor = GetMousePosition();

    for(int i = 0; i<16; i++){
        CheckCollisionPointRec(cursor, ingredients[i].rect);
        IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    }
}

void GameDrawIngredients(Ingredient *ingredients, Rectangle screenzone){
    for (int i = 0; i<16; i++){
        DrawRectangleRec(ingredients[i].rect, RED);
    }
    DrawRectangleLinesEx((Rectangle){(screenzone.width + 60 - 960) / 2, screenzone.y, 960, screenzone.height}, 1.5, RED);   
}

void GameInitCauldron();