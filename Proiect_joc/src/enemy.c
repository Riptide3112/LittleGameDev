#include "enemy.h"
#include <SDL2/SDL.h>

void initEnemies(Enemy *enemies, int count){
    int groups[3][2] = {{400,200},{600,400},{200,300}};
    for(int i=0;i<count;i++){
        enemies[i].rect.x = groups[i%3][0] + (i/3)*100;
        enemies[i].rect.y = groups[i%3][1] + (i/3)*100;
        enemies[i].rect.w = 50;
        enemies[i].rect.h = 50;
        enemies[i].alive = 1;
    }
}

void updateEnemies(Enemy *enemies, int count, SDL_Rect *playerRect, SDL_Rect *playerAttack, int attacking){
    for(int i=0;i<count;i++){
        if(!enemies[i].alive) continue;

        // atac simplu: dacă playerul atacă și se intersectează atacBox cu monstrul
        if(attacking && SDL_HasIntersection(playerAttack, &enemies[i].rect)){
            enemies[i].alive = 0;
        }

        // mișcare simplă: monștrii se apropie de player
        int dx = 0, dy = 0;
        if(enemies[i].rect.x < playerRect->x) dx = 1;
        if(enemies[i].rect.x > playerRect->x) dx = -1;
        if(enemies[i].rect.y < playerRect->y) dy = 1;
        if(enemies[i].rect.y > playerRect->y) dy = -1;

        enemies[i].rect.x += dx;
        enemies[i].rect.y += dy;
    }
}

void drawEnemies(Enemy *enemies, int count, SDL_Renderer *renderer, SDL_Rect *camera){
    for(int i=0;i<count;i++){
        if(!enemies[i].alive) continue;
        SDL_Rect dst = {enemies[i].rect.x - camera->x, enemies[i].rect.y - camera->y,
                        enemies[i].rect.w, enemies[i].rect.h};
        SDL_SetRenderDrawColor(renderer, 255,0,0,255); // roșu
        SDL_RenderFillRect(renderer, &dst);
    }
}
