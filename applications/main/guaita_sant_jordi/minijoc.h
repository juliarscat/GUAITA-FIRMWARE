#ifndef GUAITA_MINIJOC_H
#define GUAITA_MINIJOC_H
#include <furi.h>
#include <gui/gui.h>
#include <input/input.h>
#include <furi_hal.h>
#include <storage/storage.h>
#include <stdio.h>
#include <stdlib.h>

static void center(Canvas* c,int y,const char* s) {
    canvas_draw_str_aligned(c,64,y,AlignCenter,AlignTop,s);
}
static inline uint32_t random_next(uint32_t* seed) {
    *seed=*seed*1664525u+1013904223u;
    return *seed>>16;
}
static void border(Canvas* c) {
    canvas_draw_frame(c,0,0,128,64);
    canvas_draw_line(c,1,13,126,13);
}
typedef enum { Intro, Playing, Won, Lost } Phase;
#endif
