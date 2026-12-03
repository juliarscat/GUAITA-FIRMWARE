#include "../../../guaita_cultura_common/cultura.h"
#define APP_ENTRY calendari_app
typedef struct {uint16_t year;uint8_t month,day,kind;const char* label;} Event;
enum {Laboral,Local,Tradicio,Diada};
static const Event events[]={
 {2026,1,1,Laboral,"Cap d'Any"},{2026,1,6,Laboral,"Reis"},{2026,4,3,Laboral,"Divendres Sant"},
 {2026,4,6,Laboral,"Dilluns de Pasqua"},{2026,5,1,Laboral,"Festa del Treball"},
 {2026,6,24,Laboral,"Sant Joan"},{2026,8,15,Laboral,"L'Assumpcio"},{2026,9,11,Laboral,"Diada Nacional"},
 {2026,10,12,Laboral,"12 d'octubre"},{2026,12,8,Laboral,"La Purissima"},
 {2026,12,25,Laboral,"Nadal"},{2026,12,26,Laboral,"Sant Esteve"},
 {2027,1,1,Laboral,"Cap d'Any"},{2027,1,6,Laboral,"Reis"},{2027,3,26,Laboral,"Divendres Sant"},
 {2027,3,29,Laboral,"Dilluns de Pasqua"},{2027,5,1,Laboral,"Festa del Treball"},
 {2027,6,24,Laboral,"Sant Joan"},{2027,9,11,Laboral,"Diada Nacional"},
 {2027,10,12,Laboral,"12 d'octubre"},{2027,11,1,Laboral,"Tots Sants"},
 {2027,12,6,Laboral,"Dia de la Constitucio"},{2027,12,8,Laboral,"La Purissima"},{2027,12,25,Laboral,"Nadal"},
 {2026,5,25,Local,"Segona Pasqua"},{2026,9,24,Local,"La Merce"},
 {2027,5,17,Local,"Segona Pasqua"},{2027,9,24,Local,"La Merce"},
 {0,1,5,Tradicio,"Cavalcada de Reis"},{0,1,17,Tradicio,"Sant Antoni i els Tres Tombs"},
 {0,4,23,Diada,"Sant Jordi"},{0,4,27,Diada,"Mare de Deu de Montserrat"},
 {0,6,23,Tradicio,"Revetlla de Sant Joan"},{0,6,24,Tradicio,"Sant Joan"},
 {0,8,15,Tradicio,"Mare de Deu d'Agost"},{0,9,11,Diada,"Diada Nacional de Catalunya"},
 {0,9,24,Tradicio,"La Merce"},{0,10,31,Tradicio,"Castanyada"},
 {0,11,1,Tradicio,"Tots Sants"},{0,12,24,Tradicio,"Fer cagar el Tio"},
 {0,12,25,Tradicio,"Nadal"},{0,12,26,Tradicio,"Sant Esteve"},
 {0,12,28,Tradicio,"Sants Innocents"},{0,12,31,Tradicio,"L'Home dels Nassos"},
};
typedef struct {DateTime d;uint8_t which;bool aran;} State;
static State initial(void){return (State){.d=today()};}
static unsigned match(const State* s,const Event** choices){
    unsigned count=0;const DateTime* d=&s->d;
    static const Event festa_aran={0,6,17,Laboral,"Festa d'Aran"};
    if(s->aran&&d->month==6&&d->day==17&&(d->year==2026||d->year==2027))
        choices[count++]=&festa_aran;
    for(unsigned i=0;i<sizeof(events)/sizeof(events[0]);i++){
        const Event* e=&events[i];
        if(e->month!=d->month||e->day!=d->day||(e->year&&e->year!=d->year))continue;
        if(s->aran&&(e->kind==Local||(e->kind==Laboral&&
           ((d->year==2026&&d->month==12&&d->day==26)||(d->year==2027&&d->month==3&&d->day==29)))))continue;
        if(count<4)choices[count++]=e;
    }
    return count;
}
static void update(State* s,InputKey key){
    if(key==InputKeyOk){s->which++;return;}
    s->which=0;
    if(key==InputKeyLeft||key==InputKeyRight)advance(&s->d,key==InputKeyRight?1:-1);
    else if(key==InputKeyUp)s->d=today();
    else if(key==InputKeyDown)s->aran=!s->aran;
}
static void paint(Canvas* c,const State* s){
    char label[32];snprintf(label,sizeof(label),"%u %s %u",s->d.day,months(s->d.month),s->d.year);
    header(c,label,"< > dia | OK mes | Av zona");
    const Event* choices[4];unsigned n=match(s,choices);
    if(!n){wrap(c,23,s->d.year==2026||s->d.year==2027?"Cap entrada per a aquest dia.":"Sense dades laborals per a aquest any.");return;}
    const Event* current=choices[s->which%n];
    const char* tags[]={s->aran?"Laboral (Aran)":"Laboral Catalunya","Festa local: Barcelona","Tradicio","Diada o commemoracio"};
    line_utf(c,5,23,tags[current->kind]);wrap(c,34,current->label);
    if(n>1){snprintf(label,sizeof(label),"%u/%u",1+s->which%n,n);line_utf(c,105,23,label);}
}
#include "../../../guaita_cultura_common/cultura_run.h"
