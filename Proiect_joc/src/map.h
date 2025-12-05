#ifndef MAP_H

#include <SDL2/SDL.h>

#define MAP_W 50
#define MAP_H 50
#define TILE_SIZE 64

typedef struct {
    int tiles[MAP_H][MAP_W];
    SDL_Rect camera;
} Map;

void initMap(Map *m);
void drawMap(Map *m, SDL_Renderer *renderer);

#endif
