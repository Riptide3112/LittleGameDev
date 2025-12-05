#include "map.h"
#include <SDL2/SDL.h>

void initMap(Map *m){
    for(int y=0;y<MAP_H;y++)
        for(int x=0;x<MAP_W;x++)
            if(x==0||y==0||x==MAP_W-1||y==MAP_H-1) m->tiles[y][x]=1;
            else m->tiles[y][x]=0;

    m->camera.x = 0;
    m->camera.y = 0;
    m->camera.w = 800;
    m->camera.h = 600;
}

void drawMap(Map *m, SDL_Renderer *renderer){
    for(int y=0;y<MAP_H;y++){
        for(int x=0;x<MAP_W;x++){
            if(m->tiles[y][x]==1){
                SDL_Rect tile = {x*TILE_SIZE - m->camera.x, y*TILE_SIZE - m->camera.y, TILE_SIZE, TILE_SIZE};
                SDL_SetRenderDrawColor(renderer,150,150,150,255);
                SDL_RenderFillRect(renderer,&tile);
            }
        }
    }
}
