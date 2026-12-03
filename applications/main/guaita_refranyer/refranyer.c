#include "../../../guaita_cultura_common/cultura.h"
#define APP_ENTRY refranyer_app
typedef struct {unsigned index;bool meaning,daily;} State;
typedef struct {const char* saying;const char* meaning;} Entry;
static const Entry entries[]={
 {"A poc a poc i bona lletra.","La feina ben feta demana temps i cura."},
 {"Qui dia passa, any empeny.","Els dies van passant, encara que fem poca cosa."},
 {"De mica en mica s'omple la pica.","Amb aportacions petites i constants es fa molt."},
 {"Al maig, cada dia un raig.","El maig sol portar ruixats frequents."},
 {"Pel juny, la falc al puny.","El juny arriba el temps de segar."},
 {"Per Nadal, cada ovella al seu corral.","Per Nadal es costum de reunir-se a casa."},
 {"Qui no te feina, el gat pentina.","Qui esta desvagat acaba fent coses poc utils."},
 {"Home previngut val per dos.","Preveure els problemes ajuda a resoldre'ls."},
 {"D'on no n'hi ha, no en raja.","D'alla on manca una cosa no se'n pot treure."},
 {"On hi ha fum, hi ha foc.","Alguns senyals fan pensar que hi ha un problema."},
 {"Tant va el cantir a la font que es trenca.","Si repeteixes una accio arriscada, algun dia fallara."},
 {"Boca tancada no hi entren mosques.","Callar a temps pot estalviar maldecaps."},
 {"Qui te boca s'equivoca.","Tothom pot errar quan parla."},
 {"Cada terra fa sa guerra.","A cada lloc es fan les coses a la seva manera."},
 {"Qui matina fa farina.","Comencar d'hora ajuda a fer mes feina."},
 {"Any de neu, any de Deu.","La neu aporta reserves d'aigua i afavoreix les collites."},
 {"El que no vulguis per tu, no ho vulguis per ningu.","Tracta els altres com voldries que et tractessin."},
 {"Marc ventos i abril plujos fan el maig florit i hermos.","El temps de primavera afavoreix la florida."},
 {"A l'estiu, tota cuca viu.","El bon temps facilita la vida dels animals petits."},
 {"Qui sembra vents recull tempestats.","Els actes imprudents poden tenir consequencies greus."},
 {"No diguis blat fins que no sigui al sac i ben lligat.","Dona una cosa per feta nomes quan la tinguis assegurada."},
 {"Per Sant Joan, bacores.","Al voltant de Sant Joan maduren les primeres figues."},
 {"Cel rogent, pluja o vent.","El cel vermell es pren com un senyal de canvi de temps."},
 {"Tal faras, tal trobaras.","La manera com tractes els altres pot tornar-te un dia."},
 {"A l'abril, aigues mil.","L'abril es un mes en que acostuma a ploure sovint."},
 {"A mal temps, bona cara.","Conve mantenir el bon anim quan les coses es compliquen."},
 {"A la taula i al llit, al primer crit.","A l'hora de menjar o d'anar a dormir, no cal fer-se pregar."},
 {"Alla on vagis, fes com vegis.","Adapta't als costums del lloc on ets."},
 {"Amics, pocs i bons.","Val mes tenir amics de confianca que moltes coneixences."},
 {"Amb pa i vi es fa cami.","Amb el necessari es pot tirar endavant."},
 {"Ase que no coneguis, no li toquis les orelles.","Ves amb compte quan no coneixes la reaccio d'algu."},
 {"Bon vent i barca nova.","Desig de bon viatge o comiat quan algu se'n va."},
 {"Cada cosa al seu temps.","Tot te el seu moment."},
 {"Com mes serem, mes riurem.","Amb mes companyia, una trobada pot ser mes divertida."},
 {"D'ulls que no veuen, cor que no sent.","Allo que ignorem acostuma a fer-nos menys mal."},
 {"De porc i de senyor se n'ha de venir de mena.","El taranna es fa evident en la manera d'actuar."},
 {"Deu dona faves a qui no te queixals.","De vegades rep una oportunitat qui no la pot aprofitar."},
 {"El mes calent es a l'aiguera.","Encara queda molt per fer."},
 {"El peix gros es menja el petit.","El mes poderos sovint s'imposa al mes feble."},
 {"Els testos s'assemblen a les olles.","Els fills sovint s'assemblen als pares."},
 {"En casa del ferrer, ganivet de fusta.","A casa d'un especialista de vegades hi manca allo que fa."},
 {"Feta la llei, feta la trampa.","Quan apareix una norma, algu en busca l'escletxa."},
 {"Feina feta no te destorb.","Acabar una tasca a temps evita entrebancs."},
 {"Gat escaldat, amb aigua tebia en te prou.","Una mala experiencia ens torna mes prudents."},
 {"Ja pots xiular, si l'ase no vol beure.","Insistir serveix de poc si l'altre no hi vol collaborar."},
 {"La cabra sempre tira al mont.","Cadascu tendeix a tornar als seus costums."},
 {"La unio fa la forca.","Treballar plegats permet arribar mes lluny."},
 {"Mes val tard que mai.","Es millor fer una cosa amb retard que deixar-la per fer."},
 {"Mes val sol que mal acompanyat.","Es preferible estar sol que amb males companyies."},
 {"Mes val un pardal a la ma que una perdiu en l'aire.","Un be segur val mes que una promesa incerta."},
 {"No es pot dir mal que no surti a la cara.","La malvolenca acaba reflectint-se en com actuem."},
 {"No hi ha dissabte sense sol ni diumenge sense festa.","Evoca el costum de reservar el cap de setmana per esbargir-se."},
 {"No hi ha mal que cent anys duri.","Les males epoques s'acaben."},
 {"No hi ha pitjor sord que qui no vol oir.","Qui es nega a escoltar no atendra raons."},
 {"No tot el que lluu es or.","Les aparences poden enganyar."},
 {"Pagant, Sant Pere canta.","Amb diners, sovint s'aconsegueix allo que semblava dificil."},
 {"Pel febrer, abriga't be.","Al febrer encara sol fer fred."},
 {"Per Sant Antoni, un pas de dimoni.","Al gener ja es nota que el dia es comenca a allargar."},
 {"Per Santa Llucia, un pas de puca.","Al voltant de Santa Llucia la tarda comenca a guanyar llum."},
 {"Per Nadal, un pas de pardal.","Pels volts de Nadal el dia comenca a creixer."},
 {"Qui canta, els seus mals espanta.","Cantar ajuda a esvair els maldecaps."},
 {"Qui espera, desespera.","Una espera llarga esgota la paciencia."},
 {"Qui estalvia quan te, menja quan vol.","Guardar una part del que tenim ajuda quan en falta."},
 {"Qui fa un cove, fa un cistell.","Qui domina una feina pot fer-ne una de semblant."},
 {"Qui guarda quan te, troba quan vol.","Desar a temps permet recuperar allo que necessitem."},
 {"Qui juga amb foc es crema.","Jugar amb una situacio perillosa pot tenir consequencies."},
 {"Qui molt abraca, poc estreny.","Si volem fer massa coses alhora, costa fer-les be."},
 {"Qui no plora, no mama.","Per obtenir ajuda de vegades cal anar-la a demanar."},
 {"Qui no vulgui pols, que no vagi a l'era.","Si vols evitar un inconvenient, defuig allo que el provoca."},
 {"Qui paga mana.","Qui posa els diners sovint decideix."},
 {"Qui perd els origens perd identitat.","Les arrels ajuden a entendre qui som."},
 {"Qui riu l'ultim riu millor.","Val mes esperar el desenllac abans de celebrar la victoria."},
 {"Qui s'alca de mati pixa on vol.","Qui arriba aviat sol trobar mes opcions."},
 {"Qui tingui cua de palla que no s'acosti al foc.","Qui te una feblesa hauria d'evitar exposar-la."},
 {"Qui va amb un coix, al cap de l'any ho son tots dos.","Els costums de les companyies se'ns encomanen."},
 {"Qui va a Roma perd la cadira.","Qui deixa un lloc buit pot trobar-lo ocupat quan torna."},
 {"Roda el mon i torna al Born.","Despres de voltar molt, sovint tornem al lloc de partida."},
 {"Tants caps, tants barrets.","Cadascu te el seu parer."},
 {"Tot bon catala te fred despres de dinar.","Dita humoristica sobre la fredor despres dels apats."},
 {"Una flor no fa estiu.","Un cas aillat no permet donar res per fet."},
 {"Una oreneta no fa estiu.","Un sol senyal no basta per treure una conclusio."},
 {"Val mes manya que forca.","L'enginy pot resoldre allo que la forca no pot."},
 {"Voler es poder.","La voluntat ajuda a superar dificultats."},
 {"Xino-xano s'arriba lluny.","Amb constancia es pot avancar sense correr."},
};
#define COUNT (sizeof(entries)/sizeof(entries[0]))
static State initial(void){
    DateTime d=today();unsigned n=d.day-1;
    for(int m=1;m<d.month;m++)n+=days(d.year,m);
    return (State){.index=(n+d.year)%COUNT,.daily=true};
}
static void update(State* s,InputKey k){
    if(k==InputKeyOk)s->meaning=!s->meaning;
    else if(k==InputKeyDown)*s=initial();
    else if(k==InputKeyUp){
        s->index=(s->index+1+furi_hal_random_get()%(COUNT-1))%COUNT;
        s->daily=false;s->meaning=false;
    }else if(k==InputKeyLeft||k==InputKeyRight){
        s->index=(s->index+(k==InputKeyRight?1:COUNT-1))%COUNT;
        s->daily=false;s->meaning=false;
    }
}
static void paint(Canvas* c,const State* s){
    const Entry* e=&entries[s->index];
    header(c,s->meaning?"Significat":s->daily?"Refrany del dia":"El refranyer","OK sentit | Amunt atzar");
    wrap(c,23,s->meaning?e->meaning:e->saying);
}
#include "../../../guaita_cultura_common/cultura_run.h"
