#include "../../../guaita_cultura_common/cultura.h"
#define APP_ENTRY santoral_app
typedef struct {uint8_t month,day;const char* name;} Saint;
static const Saint saints[]={
#include "sants.h"
};
typedef struct {DateTime d;} State;
static State initial(void){return (State){.d=today()};}
static void update(State* s,InputKey key){
    if(key==InputKeyOk)*s=initial();
    else if(key==InputKeyLeft||key==InputKeyRight)advance(&s->d,key==InputKeyRight?1:-1);
    else if(key==InputKeyUp||key==InputKeyDown){
        int m=s->d.month+(key==InputKeyUp?1:-1);
        if(m==13){if(s->d.year==2099)return;s->d.year++;m=1;}
        if(m==0){if(s->d.year==2000)return;s->d.year--;m=12;}
        s->d.month=m;
        int n=days(s->d.year,m);if(s->d.day>n)s->d.day=n;
    }
}
static void paint(Canvas* c,const State* s){
    char date[32];snprintf(date,sizeof(date),"Santoral | %u %s",s->d.day,months(s->d.month));
    header(c,date,"< > dia | Am/Av mes | OK avui");
    for(unsigned i=0;i<sizeof(saints)/sizeof(saints[0]);i++)
        if(saints[i].month==s->d.month&&saints[i].day==s->d.day){wrap(c,26,saints[i].name);return;}
    wrap(c,24,"Aquest dia encara no te cap entrada a la seleccio.");
}
#include "../../../guaita_cultura_common/cultura_run.h"
