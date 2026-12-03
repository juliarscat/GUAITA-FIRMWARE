#include "minijoc.h"
#define APP_ENTRY correfoc_app
#define TICK_MS 68

typedef struct {int8_t x,y,dx,dy;} Spark;
typedef struct {
    Phase phase;
    Spark sparks[12];
    uint32_t rng;
    uint16_t tick;
    uint8_t lives,round,grace,shot,source;
    int x,y,dir;
} Game;

static void reset(Game* g,uint32_t seed) {
    *g=(Game){.phase=Playing,.lives=3,.round=1,.x=64,.y=51,.rng=seed,.source=32};
}
static float step(Game* g) {
    ++g->tick;
    if(g->tick>=675){g->phase=Won;return 760;}
    g->round=1+g->tick/225;
    if(g->grace)g->grace--;
    if(!g->shot) {
        g->source=20+random_next(&g->rng)%88;
        g->dir=(g->x>=g->source)?1:-1;
        g->shot=12;
    } else if(--g->shot==0) {
        uint8_t added=0;
        for(int i=0;i<12&&added<g->round+1;i++)if(!g->sparks[i].dy){
            g->sparks[i]=(Spark){.x=g->source,.y=26,.dx=g->dir*((int)added-1),.dy=2+g->round};
            added++;
        }
    }
    for(int i=0;i<12;i++){
        Spark* s=&g->sparks[i];
        if(!s->dy)continue;
        s->x+=s->dx;s->y+=s->dy;
        if(s->x<3||s->x>124||s->y>60){s->dy=0;continue;}
        if(!g->grace&&abs(g->x-s->x)<7&&abs(g->y-s->y)<7) {
            s->dy=0;g->grace=17;
            if(!--g->lives)g->phase=Lost;
            return 145;
        }
    }
    return 0;
}
static float press(Game* g,InputKey key,bool repeat) {
    UNUSED(repeat);
    int dx=(key==InputKeyRight)-(key==InputKeyLeft);
    int dy=(key==InputKeyDown)-(key==InputKeyUp);
    g->x+=dx*5;g->y+=dy*4;
    if(g->x<6)g->x=6;
    if(g->x>121)g->x=121;
    if(g->y<35)g->y=35;
    if(g->y>56)g->y=56;
    return 0;
}
static void paint(Canvas* c,const Game* g) {
    border(c);
    center(c,3,"CORREFOC");
    if(g->phase==Intro) {
        center(c,19,"Esquiva les espurnes");
        center(c,32,"Mira els senyals del diable");
        center(c,49,"OK: som-hi!");
        return;
    }
    if(g->phase!=Playing) {
        center(c,22,g->phase==Won?"Festa acabada!":"Hem pres mal!");
        char result[27];snprintf(result,sizeof(result),"Temps: %u s",(unsigned)(g->tick*68/1000));
        center(c,36,result);center(c,50,"OK: torna-hi");return;
    }
    char info[19];snprintf(info,sizeof(info),"R%u",g->round);canvas_draw_str(c,4,10,info);
    snprintf(info,sizeof(info),"%uV",g->lives);canvas_draw_str(c,108,10,info);
    int x=g->source;
    canvas_draw_disc(c,x,20,3);
    canvas_draw_line(c,x-4,15,x-2,19);
    canvas_draw_line(c,x+3,15,x+2,19);
    canvas_draw_line(c,x,22,x,28);
    canvas_draw_line(c,x,25,x+g->dir*9,22);
    canvas_draw_line(c,x+g->dir*9,21,x+g->dir*16,31);
    canvas_draw_line(c,x+g->dir*13,29,x+g->dir*19,28);
    if(g->shot&&g->shot<6)canvas_draw_circle(c,x+g->dir*16,31,3);
    for(int i=0;i<12;i++)if(g->sparks[i].dy) {
        Spark s=g->sparks[i];canvas_draw_line(c,s.x-2,s.y,s.x+2,s.y);
        canvas_draw_line(c,s.x,s.y-2,s.x,s.y+2);
    }
    if(!g->grace||g->grace%4<2) {
        canvas_draw_disc(c,g->x,g->y-3,2);
        canvas_draw_line(c,g->x,g->y-1,g->x,g->y+4);
        canvas_draw_line(c,g->x-3,g->y+4,g->x+3,g->y+4);
    }
}
#include "run.h"
