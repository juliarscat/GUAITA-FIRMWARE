#include "minijoc.h"
#define APP_ENTRY sant_jordi_app
#define TICK_MS 100

typedef struct {
    Phase phase;
    uint8_t room,items,clock;
    int x,y;
} Game;
typedef struct {int x,y,w,h;} Tile;
static const Tile walls[3][2]={
    {{47,23,9,24},{78,43,9,15}},
    {{32,41,38,10},{77,16,10,21}},
    {{31,32,14,24},{66,17,10,24}},
};
static void reset(Game* g,uint32_t seed) {
    UNUSED(seed);
    *g=(Game){.phase=Playing,.x=12,.y=38};
}
static float step(Game* g) {
    ++g->clock;
    return 0;
}
static bool collision(int x,int y,Tile block) {
    return x+3>=block.x&&x-3<block.x+block.w&&y+4>=block.y&&y-4<block.y+block.h;
}
static float press(Game* g,InputKey key,bool repeat) {
    if(key==InputKeyOk&&!repeat) {
        int object_x=g->room==0?101:g->room==1?108:102;
        int object_y=g->room==0?29:g->room==1?48:32;
        if(abs(g->x-object_x)<14&&abs(g->y-object_y)<12) {
            if(g->room==2){g->phase=Won;return 780;}
            g->items|=1u<<g->room;
            return 630;
        }
        return 0;
    }
    int x=g->x+4*((key==InputKeyRight)-(key==InputKeyLeft));
    int y=g->y+4*((key==InputKeyDown)-(key==InputKeyUp));
    if(x>=122&&g->room<2&&(g->items&(1u<<g->room))) {
        g->room++;g->x=8;g->y=38;return 490;
    }
    if(x<5||x>122||y<19||y>58)return 0;
    for(int i=0;i<2;i++)if(collision(x,y,walls[g->room][i]))return 0;
    g->x=x;g->y=y;
    return 0;
}
static void paint(Canvas* c,const Game* g) {
    border(c);
    center(c,3,g->phase==Playing?(g->room==0?"LA ROSA":g->room==1?"EL LLIBRE":"EL DRAC"):"SANT JORDI");
    if(g->phase==Intro) {
        center(c,19,"Porta rosa i llibre al drac");
        center(c,32,"Fletxes: mou-te   OK: agafa");
        center(c,49,"OK: som-hi!");return;
    }
    if(g->phase==Won) {
        center(c,21,"El drac vol llegir!");
        center(c,35,"Bona diada!");
        center(c,49,"OK: torna-hi");return;
    }
    for(int i=0;i<2;i++){
        Tile tile=walls[g->room][i];
        canvas_draw_frame(c,tile.x,tile.y,tile.w,tile.h);
        for(int y=tile.y+3;y<tile.y+tile.h;y+=4)
            canvas_draw_line(c,tile.x+1,y,tile.x+tile.w-2,y);
    }
    if(g->room==0&&!(g->items&1)){
        canvas_draw_disc(c,101,25,4);canvas_draw_line(c,101,29,101,35);
        canvas_draw_line(c,101,32,105,30);
    }
    if(g->room==1&&!(g->items&2)){
        canvas_draw_frame(c,101,44,15,9);
        canvas_draw_line(c,108,44,108,52);
    }
    if(g->room==2) {
        canvas_draw_rframe(c,88,23,29,16,5);
        canvas_draw_disc(c,100,29,2);canvas_draw_line(c,107,34,114,34);
        canvas_draw_line(c,92,24,95,20);
    } else if(g->items&(1u<<g->room)) {
        canvas_draw_line(c,120,21,125,24);
        canvas_draw_line(c,125,24,120,27);
    }
    canvas_draw_disc(c,g->x,g->y-3,2);
    canvas_draw_line(c,g->x,g->y-1,g->x,g->y+3);
    canvas_draw_line(c,g->x-2,g->y+4,g->x+2,g->y+4);
}
#include "run.h"
