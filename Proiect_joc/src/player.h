#ifndef PLAYER_H
#define PLAYER_H

#include <SDL2/SDL.h>

typedef struct {
    SDL_Rect rect;
    int attackDirX;
    int attackDirY;
    int attacking;
    SDL_Rect attackBox;
    Uint32 lastAttackTime;
} Player;

void initPlayer(Player *p);
void handlePlayerEvent(Player *p, SDL_Event *e);
void updatePlayer(Player *p, const Uint8 *state);
void drawPlayer(Player *p, SDL_Renderer *renderer, SDL_Rect *camera);

#endif
