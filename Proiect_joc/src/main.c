#include <SDL2/SDL.h>
#include "player.h"
#include "enemy.h"
#include "map.h"

int main(int argc, char* argv[]){
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow("Prototype",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        800,600,SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED);

    SDL_Event e;
    int running=1;

    // player
    Player player;
    initPlayer(&player);

    // map
    Map map;
    initMap(&map);

    // enemies
    int enemyCount = 9; // 3 grupuri x 3
    Enemy enemies[enemyCount];
    initEnemies(enemies, enemyCount);

    while(running){
        // event loop
        while(SDL_PollEvent(&e)){
            if(e.type==SDL_QUIT) running=0;
            handlePlayerEvent(&player, &e);
        }

        // mișcare player
        const Uint8 *state = SDL_GetKeyboardState(NULL);
        updatePlayer(&player, state);

        // update monștri
        updateEnemies(enemies, enemyCount, &player.rect, &player.attackBox, player.attacking);

        // camera urmărește player
        map.camera.x = player.rect.x + player.rect.w/2 - map.camera.w/2;
        map.camera.y = player.rect.y + player.rect.h/2 - map.camera.h/2;
        if(map.camera.x < 0) map.camera.x = 0;
        if(map.camera.y < 0) map.camera.y = 0;
        if(map.camera.x + map.camera.w > MAP_W * TILE_SIZE) map.camera.x = MAP_W * TILE_SIZE - map.camera.w;
        if(map.camera.y + map.camera.h > MAP_H * TILE_SIZE) map.camera.y = MAP_H * TILE_SIZE - map.camera.h;

        // DESENARE
        SDL_SetRenderDrawColor(renderer, 100, 200, 100, 255);
        SDL_RenderClear(renderer);

        drawMap(&map, renderer);
        drawPlayer(&player, renderer, &map.camera);
        drawEnemies(enemies, enemyCount, renderer, &map.camera);

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // ~60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
