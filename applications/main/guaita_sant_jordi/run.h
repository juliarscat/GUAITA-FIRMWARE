/* Included after the game-specific Game, reset, step, press and paint definitions. */
typedef struct {
    Game game;
    FuriMutex* lock;
    FuriMessageQueue* queue;
} App;

static void draw_callback(Canvas* canvas,void* context) {
    App* app=context;
    furi_mutex_acquire(app->lock,FuriWaitForever);
    Game snapshot=app->game;
    furi_mutex_release(app->lock);
    canvas_clear(canvas);
    canvas_set_color(canvas,ColorBlack);
    canvas_set_font(canvas,FontSecondary);
    paint(canvas,&snapshot);
}

static void queue_callback(InputEvent* event,void* context) {
    App* app=context;
    if(event->type==InputTypePress||event->type==InputTypeRepeat)
        furi_message_queue_put(app->queue,event,0);
}

int32_t APP_ENTRY(void* argument) {
    UNUSED(argument);
    App app={0};
    app.game.phase=Intro;
    app.lock=furi_mutex_alloc(FuriMutexTypeNormal);
    app.queue=furi_message_queue_alloc(12,sizeof(InputEvent));
    ViewPort* viewport=view_port_alloc();
    view_port_draw_callback_set(viewport,draw_callback,&app);
    view_port_input_callback_set(viewport,queue_callback,&app);
    Gui* gui=furi_record_open(RECORD_GUI);
    gui_add_view_port(gui,viewport,GuiLayerFullscreen);
    uint32_t now=furi_get_tick(), next=now, quiet_at=now;
    bool speaker=false;
    while(true) {
        InputEvent event;
        bool received=furi_message_queue_get(app.queue,&event,furi_ms_to_ticks(12))==FuriStatusOk;
        if(received&&event.key==InputKeyBack)break;
        now=furi_get_tick();
        if(speaker&&(int32_t)(now-quiet_at)>=0) {
            furi_hal_speaker_stop();
            furi_hal_speaker_release();
            speaker=false;
        }
        bool tick=(int32_t)(now-next)>=0;
        float cue=0;
        furi_mutex_acquire(app.lock,FuriWaitForever);
        if(tick) {
            next=now+furi_ms_to_ticks(TICK_MS);
            if(app.game.phase==Playing)cue=step(&app.game);
        }
        if(received) {
            if(app.game.phase!=Playing&&event.key==InputKeyOk&&event.type==InputTypePress) {
                reset(&app.game,now);
                cue=440;
            } else if(app.game.phase==Playing) {
                float button=press(&app.game,event.key,event.type==InputTypeRepeat);
                if(button)cue=button;
            }
        }
        furi_mutex_release(app.lock);
        if(cue>0) {
            if(!speaker)speaker=furi_hal_speaker_acquire(0);
            if(speaker) {
                furi_hal_speaker_start(cue,.20f);
                quiet_at=now+furi_ms_to_ticks(95);
            }
        }
        if(tick||received)view_port_update(viewport);
    }
    if(speaker) {
        furi_hal_speaker_stop();
        furi_hal_speaker_release();
    }
    view_port_enabled_set(viewport,false);
    gui_remove_view_port(gui,viewport);
    view_port_free(viewport);
    furi_record_close(RECORD_GUI);
    furi_message_queue_free(app.queue);
    furi_mutex_free(app.lock);
    return 0;
}
