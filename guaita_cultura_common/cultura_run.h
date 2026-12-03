typedef struct {
    State state;
    FuriMutex* lock;
    FuriMessageQueue* keys;
} App;

static void draw_callback(Canvas* c,void* context){
    App* app=context;
    furi_mutex_acquire(app->lock,FuriWaitForever);
    State snapshot=app->state;
    furi_mutex_release(app->lock);
    canvas_clear(c);canvas_set_color(c,ColorBlack);
    paint(c,&snapshot);
}
static void input_callback(InputEvent* e,void* context){
    App* app=context;
    if(e->type==InputTypePress||(e->type==InputTypeRepeat&&e->key!=InputKeyOk))
        furi_message_queue_put(app->keys,&e->key,0);
}
int32_t APP_ENTRY(void* argument){
    UNUSED(argument);
    App app={.state=initial()};
    app.lock=furi_mutex_alloc(FuriMutexTypeNormal);
    app.keys=furi_message_queue_alloc(8,sizeof(InputKey));
    ViewPort* viewport=view_port_alloc();
    view_port_draw_callback_set(viewport,draw_callback,&app);
    view_port_input_callback_set(viewport,input_callback,&app);
    Gui* gui=furi_record_open(RECORD_GUI);
    gui_add_view_port(gui,viewport,GuiLayerFullscreen);
    for(;;){
        InputKey key;
        if(furi_message_queue_get(app.keys,&key,FuriWaitForever)!=FuriStatusOk)continue;
        if(key==InputKeyBack)break;
        furi_mutex_acquire(app.lock,FuriWaitForever);
        update(&app.state,key);
        furi_mutex_release(app.lock);
        view_port_update(viewport);
    }
    view_port_enabled_set(viewport,false);
    gui_remove_view_port(gui,viewport);
    view_port_free(viewport);
    furi_record_close(RECORD_GUI);
    furi_message_queue_free(app.keys);
    furi_mutex_free(app.lock);
    return 0;
}
