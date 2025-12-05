#ifndef ENEMY_H
#define ENEMY_H

#include <SDL2/SDL.h>

typedef struct {
    SDL_Rect rect;
    int alive;
} Enemy;

void initEnemies(Enemy *enemies, int count);
void updateEnemies(Enemy *enemies, int count, SDL_Rect *playerRect, SDL_Rect *playerAttack, int attacking);
void drawEnemies(Enemy *enemies, int count, SDL_Renderer *renderer, SDL_Rect *camera);

#endif
