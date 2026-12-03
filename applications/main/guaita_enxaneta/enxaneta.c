#include <furi.h>
#include <gui/gui.h>
#include <input/input.h>
#include <storage/storage.h>
#include <stdio.h>
#include "game.h"

#define DATA_DIR EXT_PATH("apps_data/guaita_enxaneta")
#define RECORD_FILE DATA_DIR "/record.bin"

typedef struct {
    Game game;
    uint16_t record;
    bool intro;
    FuriMutex* lock;
    FuriMessageQueue* queue;
} App;

static void load_record(App* app) {
    Storage* storage=furi_record_open(RECORD_STORAGE);
    File* file=storage_file_alloc(storage);
    if(storage_file_open(file,RECORD_FILE,FSAM_READ,FSOM_OPEN_EXISTING)) {
        uint16_t record=0;
        if(storage_file_read(file,&record,sizeof(record))==sizeof(record) && record<=152)
            app->record=record;
    }
    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);
}

static void save_record(uint16_t record) {
    Storage* storage=furi_record_open(RECORD_STORAGE);
    storage_common_mkdir(storage,DATA_DIR);
    File* file=storage_file_alloc(storage);
    if(storage_file_open(file,RECORD_FILE,FSAM_WRITE,FSOM_CREATE_ALWAYS))
        storage_file_write(file,&record,sizeof(record));
    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);
}

static void center(Canvas* c,int y,const char* s) {
    canvas_draw_str_aligned(c,64,y,AlignCenter,AlignTop,s);
}

static void draw_floor(Canvas* c,int x,int y,int width,bool moving) {
    if(moving) canvas_draw_frame(c,x,y,width,4);
    else canvas_draw_box(c,x,y,width,4);
    if(!moving&&width>8) {
        canvas_set_color(c,ColorWhite);
        for(int p=x+4;p<x+width-1;p+=6) canvas_draw_dot(c,p,y+1);
        canvas_set_color(c,ColorBlack);
    }
}

static void draw(Canvas* c,void* context) {
    App* app=context;
    furi_mutex_acquire(app->lock,FuriWaitForever);
    Game g=app->game;
    uint16_t record=app->record;
    bool intro=app->intro;
    furi_mutex_release(app->lock);
    canvas_clear(c);
    canvas_set_color(c,ColorBlack);
    if(intro) {
        canvas_set_font(c,FontPrimary);
        center(c,5,"ENXANETA");
        canvas_set_font(c,FontSecondary);
        center(c,22,"OK: posa un pis");
        center(c,33,"AMUNT: fes l'aleta");
        center(c,49,"OK: som-hi!");
        return;
    }
    canvas_set_font(c,FontSecondary);
    char info[28];
    snprintf(info,sizeof(info),"Punts %u   Millor %u",(unsigned)g.points,(unsigned)record);
    center(c,0,info);
    canvas_draw_line(c,6,54,121,54);
    for(int i=0;i<g.amount;i++) {
        Floor f=g.floors[i];
        draw_floor(c,f.x,49-i*4,f.width,false);
    }
    uint8_t last=g.amount-1;
    Floor top=g.floors[last];
    if(g.phase==Playing) {
        draw_floor(c,g.position,49-g.amount*4,top.width,true);
        center(c,56,"OK: pis    AMUNT: aleta");
        return;
    }
    if(g.phase==Saved) {
        int x=top.x+top.width/2,y=49-last*4-2;
        canvas_draw_disc(c,x,y-4,2);
        canvas_draw_line(c,x,y-2,x,y+1);
        canvas_draw_line(c,x,y-2,x+4,y-6);
    }
    canvas_set_color(c,ColorWhite);
    canvas_draw_box(c,0,0,128,9);
    canvas_set_color(c,ColorBlack);
    center(c,0,g.phase==Saved?"Aleta feta!":"Hem begut oli!");
    snprintf(info,sizeof(info),"%u punts   OK: torna-hi",(unsigned)(g.phase==Saved?g.points:0));
    center(c,56,info);
}

static void input(InputEvent* event,void* context) {
    App* app=context;
    if(event->type==InputTypePress) furi_message_queue_put(app->queue,event,0);
}

int32_t enxaneta_app(void* arg) {
    UNUSED(arg);
    App app={.game=game_new(),.intro=true};
    app.lock=furi_mutex_alloc(FuriMutexTypeNormal);
    app.queue=furi_message_queue_alloc(8,sizeof(InputEvent));
    load_record(&app);
    ViewPort* viewport=view_port_alloc();
    view_port_draw_callback_set(viewport,draw,&app);
    view_port_input_callback_set(viewport,input,&app);
    Gui* gui=furi_record_open(RECORD_GUI);
    gui_add_view_port(gui,viewport,GuiLayerFullscreen);
    uint32_t next=furi_get_tick()+furi_ms_to_ticks(45);
    while(true) {
        InputEvent event;
        bool pressed=furi_message_queue_get(app.queue,&event,furi_ms_to_ticks(15))==FuriStatusOk;
        if(pressed&&event.key==InputKeyBack) break;
        uint32_t now=furi_get_tick();
        uint16_t new_record=0;
        furi_mutex_acquire(app.lock,FuriWaitForever);
        if(pressed&&event.key==InputKeyOk) {
            if(app.intro||app.game.phase!=Playing) {
                app.intro=false;
                app.game=game_new();
            } else game_place(&app.game);
        }
        if(pressed&&event.key==InputKeyUp&&!app.intro) game_cash(&app.game);
        if(app.game.phase==Saved&&app.game.points>app.record) {
            new_record=app.game.points;
            app.record=new_record;
        }
        bool tick=(int32_t)(now-next)>=0;
        if(tick) {
            next=now+furi_ms_to_ticks(45);
            if(!app.intro) game_tick(&app.game);
        }
        furi_mutex_release(app.lock);
        if(new_record) save_record(new_record);
        if(tick||pressed) view_port_update(viewport);
    }
    view_port_enabled_set(viewport,false);
    gui_remove_view_port(gui,viewport);
    view_port_free(viewport);
    furi_record_close(RECORD_GUI);
    furi_message_queue_free(app.queue);
    furi_mutex_free(app.lock);
    return 0;
}
