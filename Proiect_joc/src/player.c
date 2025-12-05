#include "player.h"
#include <SDL2/SDL.h>

#define PLAYER_SPEED 4
#define ATTACK_DELAY 1500   // 1.5 secunde între atacuri
#define ATTACK_DURATION 200 // durata vizuală a atacului în ms

void initPlayer(Player *p){
    p->rect.x = 100;
    p->rect.y = 100;
    p->rect.w = 50;
    p->rect.h = 50;
    p->attackDirX = 1;
    p->attackDirY = 0;
    p->attacking = 0;
    p->attackBox.w = 40;
    p->attackBox.h = 40;

    p->lastAttackTime = 0;
}

// detectare apăsare Space
void handlePlayerEvent(Player *p, SDL_Event *e){
    if(e->type == SDL_KEYDOWN && e->key.keysym.scancode == SDL_SCANCODE_SPACE){
        Uint32 currentTime = SDL_GetTicks();
        if(currentTime - p->lastAttackTime >= ATTACK_DELAY){
            p->attacking = 1;            // atac activ
            p->lastAttackTime = currentTime;
        }
    }
}

// update mișcare și atac
void updatePlayer(Player *p, const Uint8 *state){
    int dx=0, dy=0;

    if(state[SDL_SCANCODE_W]) dy -= PLAYER_SPEED, p->attackDirY=-1, p->attackDirX=0;
    if(state[SDL_SCANCODE_S]) dy += PLAYER_SPEED, p->attackDirY=1, p->attackDirX=0;
    if(state[SDL_SCANCODE_A]) dx -= PLAYER_SPEED, p->attackDirX=-1, p->attackDirY=0;
    if(state[SDL_SCANCODE_D]) dx += PLAYER_SPEED, p->attackDirX=1, p->attackDirY=0;

    p->rect.x += dx;
    p->rect.y += dy;

    // update attack box
    p->attackBox.x = p->rect.x + (p->attackDirX>0?p->rect.w:p->attackDirX<0?-p->attackBox.w:p->rect.w/2 - p->attackBox.w/2);
    p->attackBox.y = p->rect.y + (p->attackDirY>0?p->rect.h:p->attackDirY<0?-p->attackBox.h:p->rect.h/2 - p->attackBox.h/2);

    // resetează atacul după durata vizuală
    if(p->attacking){
        Uint32 currentTime = SDL_GetTicks();
        if(currentTime - p->lastAttackTime >= ATTACK_DURATION){
            p->attacking = 0;
        }
    }
}

// desenare player și atac
void drawPlayer(Player *p, SDL_Renderer *renderer, SDL_Rect *camera){
    SDL_Rect dst = {p->rect.x - camera->x, p->rect.y - camera->y, p->rect.w, p->rect.h};
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // player albastru
    SDL_RenderFillRect(renderer, &dst);

    if(p->attacking){
        SDL_Rect drawAttack = p->attackBox;
        drawAttack.x -= camera->x;
        drawAttack.y -= camera->y;
        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 128); // atac galben
        SDL_RenderFillRect(renderer, &drawAttack);
    }
}
