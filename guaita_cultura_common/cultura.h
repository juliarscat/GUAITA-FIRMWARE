#ifndef GUAITA_CULTURA_H
#define GUAITA_CULTURA_H
#include <furi.h>
#include <furi_hal.h>
#include <gui/gui.h>
#include <input/input.h>
#include <stdio.h>
#include <string.h>

static inline int leap(int y) { return y%4==0&&(y%100!=0||y%400==0); }
static inline int days(int y,int m) {
    const uint8_t counts[]={31,28,31,30,31,30,31,31,30,31,30,31};
    return counts[m-1]+(m==2&&leap(y));
}
static inline DateTime today(void) {
    DateTime d;
    furi_hal_rtc_get_datetime(&d);
    if(d.year<2000||d.year>2099||d.month<1||d.month>12||d.day<1||d.day>days(d.year,d.month))
        d=(DateTime){.year=2026,.month=1,.day=1};
    return d;
}
static inline void advance(DateTime* d,int delta) {
    if(delta>0){
        if(d->year==2099&&d->month==12&&d->day==31)return;
        if(++d->day>days(d->year,d->month)){
            d->day=1;if(++d->month>12){d->month=1;d->year++;}
        }
    }else{
        if(d->year==2000&&d->month==1&&d->day==1)return;
        if(--d->day==0){
            if(--d->month==0){d->month=12;d->year--;}
            d->day=days(d->year,d->month);
        }
    }
}
static inline const char* months(int m){
    const char* names[]={"gener","febrer","marc","abril","maig","juny",
                         "juliol","agost","setembre","octubre","novembre","desembre"};
    return names[m-1];
}
/* The built-in font supports Latin glyphs through the glyph API, not canvas_draw_str. */
static inline uint16_t glyph(const char** s){
    const uint8_t* p=(const uint8_t*)*s;uint16_t out=*p++;
    if(out>=0xC2&&out<=0xDF&&(*p&0xC0)==0x80)out=((out&31)<<6)|(*p++&63);
    else if(out>=0x80)out='?';
    *s=(const char*)p;return out;
}
static inline int glyph_width(Canvas* c,uint16_t ch){
    int w=canvas_glyph_width(c,ch);
    return w?w:(int)canvas_glyph_width(c,'?');
}
static inline void line_utf(Canvas* c,int x,int y,const char* s){
    while(*s){
        uint16_t ch=glyph(&s);
        if(!canvas_glyph_width(c,ch))ch='?';
        canvas_draw_glyph(c,x,y,ch);
        x+=glyph_width(c,ch);
    }
}
static inline void wrap(Canvas* c,int y,const char* s){
    for(int row=0;row<4&&*s;row++,y+=9){
        const char* p=s;const char* last=NULL;int width=0;
        while(*p&&*p!='\n'){
            if(*p==' ')last=p;
            const char* prev=p;
            width+=glyph_width(c,glyph(&p));
            if(width>118){p=last&&last>s?last:prev;break;}
        }
        char text[96];size_t n=p-s;
        if(n>=sizeof(text))n=sizeof(text)-1;
        memcpy(text,s,n);text[n]=0;
        line_utf(c,5,y,text);
        s=p;while(*s==' '||*s=='\n')s++;
    }
}
static inline void header(Canvas* c,const char* title,const char* help){
    canvas_set_font(c,FontSecondary);
    line_utf(c,4,9,title);
    canvas_draw_line(c,2,12,125,12);
    canvas_draw_line(c,2,53,125,53);
    line_utf(c,4,62,help);
}
#endif
