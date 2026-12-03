#include "minijoc.h"
#define APP_ENTRY tio_app
#define TICK_MS 75
#define MAX_NOTES 7

typedef struct {
    Phase phase;
    uint32_t rng;
    uint16_t clock;
    uint8_t round,progress,notes[MAX_NOTES];
    bool showing;
} Game;

static const InputKey buttons[]={InputKeyUp,InputKeyRight,InputKeyDown,InputKeyLeft};
static const char* names[]={"AMUNT","DRETA","AVALL","ESQUERRA"};
static const char* gifts[]={"Una capsa de neules", "Una clau anglesa", "Una barretina", "Un altre Tio"};

static void reset(Game* g,uint32_t seed) {
    *g=(Game){.phase=Playing,.rng=seed,.showing=true};
    for(int i=0;i<MAX_NOTES;i++)g->notes[i]=random_next(&g->rng)%4;
}
static float step(Game* g) {
    ++g->clock;
    if(!g->showing)return 0;
    unsigned index=g->clock/10;
    if(index>=g->round+3U) {
        g->showing=false;g->clock=0;return 0;
    }
    return g->clock%10==1?300.0f+g->notes[index]*110.0f:0;
}
static float press(Game* g,InputKey key,bool repeat) {
    if(g->showing||repeat)return 0;
    int index=0;
    while(index<4&&key!=buttons[index])index++;
    if(index==4)return 0;
    if(index!=g->notes[g->progress]){g->phase=Lost;return 134;}
    if(++g->progress!=g->round+3U)return 500;
    if(++g->round==4){g->phase=Won;return 820;}
    g->progress=0;g->clock=0;g->showing=true;
    return 740;
}
static void log_draw(Canvas* c,int x,int y) {
    canvas_draw_rframe(c,x,y,43,15,4);
    canvas_draw_circle(c,x+7,y+7,6);
    canvas_draw_dot(c,x+5,y+6);canvas_draw_dot(c,x+9,y+6);
    canvas_draw_line(c,x+6,y+9,x+9,y+9);
    canvas_draw_box(c,x+2,y-2,11,3);
    canvas_draw_box(c,x+20,y+1,19,4);
    canvas_draw_line(c,x+12,y+14,x+10,y+17);
    canvas_draw_line(c,x+35,y+14,x+33,y+17);
}
static void paint(Canvas* c,const Game* g) {
    border(c);center(c,3,"FEM CAGAR EL TIO");
    if(g->phase==Intro) {
        center(c,18,"Mira les fletxes");
        center(c,31,"Repeteix amb les fletxes");
        center(c,49,"OK: som-hi!");return;
    }
    if(g->phase!=Playing) {
        center(c,19,g->phase==Won?"Tots els regals!":"Torna a picar!");
        if(g->round)center(c,33,gifts[g->round-1]);
        center(c,49,"OK: torna-hi");return;
    }
    if(g->showing) {
        center(c,16,g->round?gifts[g->round-1]:"Mira!");
        if(g->clock%10<7)center(c,31,names[g->notes[g->clock/10]]);
    } else {
        center(c,16,"Ara tu!");
        for(int i=0;i<g->round+3;i++){
            int x=28+i*10;
            if(i<g->progress)canvas_draw_box(c,x,31,6,6);
            else canvas_draw_frame(c,x,31,6,6);
        }
    }
    log_draw(c,42,44);
}
#include "run.h"
