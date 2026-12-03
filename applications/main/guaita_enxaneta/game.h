#ifndef ENXANETA_GAME_H
#define ENXANETA_GAME_H

#include <stdint.h>

typedef enum { Playing, Fallen, Saved } Phase;
typedef struct { int16_t x, width; } Floor;
typedef struct {
    Floor floors[9];
    uint16_t points;
    uint8_t amount;
    int16_t position;
    int8_t direction;
    Phase phase;
} Game;

static inline Game game_new(void) {
    return (Game){.floors={{45,38}},.amount=1,.position=9,.direction=1,.phase=Playing};
}

static inline void game_tick(Game* g) {
    if(g->phase!=Playing) return;
    int16_t width=g->floors[g->amount-1].width;
    int16_t edge=120-width;
    int16_t speed=2+(g->amount-1)/2;
    g->position+=g->direction*speed;
    if(g->position>=edge) {
        g->position=edge;
        g->direction=-1;
    } else if(g->position<=8) {
        g->position=8;
        g->direction=1;
    }
}

static inline void game_cash(Game* g) {
    if(g->phase==Playing && g->amount>1) g->phase=Saved;
}

static inline void game_place(Game* g) {
    if(g->phase!=Playing) return;
    Floor last=g->floors[g->amount-1];
    int16_t left=g->position>last.x?g->position:last.x;
    int16_t right=g->position<last.x?g->position+last.width:last.x+last.width;
    int16_t overlap=right-left;
    if(overlap<4) {
        g->phase=Fallen;
        return;
    }
    g->floors[g->amount]=(Floor){left,overlap};
    g->amount++;
    g->points+=10+overlap/4;
    if(g->amount==9) g->phase=Saved;
}

#endif
