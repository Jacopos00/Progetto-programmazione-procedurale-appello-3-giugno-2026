#include <stdio.h>
#include "gamelib.h"
#include <stdlib.h>
#include <time.h>
#include <string.h>
#define MAX_VINCITORI 3
int c;
void svuotabuffer();
char* vincitori_recenti[MAX_VINCITORI] = {NULL, NULL, NULL};

//funzioni per imposta_gioco()
static void creazione_giocatori();
static void menu_impostazione_mappa();
static void genera_mappa ();
static void inserisci_zona();
static void canc_zona();
static void stampa_mappa();
static void cancella_mappa();
static void chiudi_mappa();
static void stampa_zona(); 
static char* verifica_tipo_nemico_mr(Zona_mondoreale* zona_mondoreale);
static char* verifica_tipo_nemico_ss(Zona_soprasotto* zona_soprasotto);
static char* verifica_tipo_oggetto(Zona_mondoreale* zona_mondoreale);
static char* verifica_tipo_zona(enum Tipo_zona t);

//funzioni per gioca()
static void genera_turni_random (unsigned short ordine_giocatori[]);
static void avanza(Giocatore* giocatore, boolean* movimento);
static void combatti(Giocatore* giocatore);
static void indietreggia(Giocatore* giocatore, boolean* movimento);
static void cambia_mondo(Giocatore* giocatore, boolean* movimento);
static void stampa_giocatore(Giocatore* giocatore);
static void stampa_zona_attuale(Giocatore* giocatore);
static void raccogli_oggetto(Giocatore* giocatore);
static void utilizza_oggetto(Giocatore* giocatore);
static void menu_combattimento (Giocatore* giocatore);
static void attacca (Giocatore* giocatore);
static void passa(Giocatore* giocatore, boolean* turno_terminato);
static Nemico_zona* genera_nemico_mondoreale(Zona_mondoreale* zona_mr, unsigned short possibilita);
static Nemico_zona* genera_nemico_soprasotto(Zona_soprasotto* zona_ss, unsigned short possibilita);
static char* verifica_zaino(enum Tipo_oggetto oggetto);
static void stampa_nemico (Giocatore* giocatore);
static void attiva_oggetto (Giocatore*, enum Tipo_oggetto oggetto);
static boolean verifica_presenza_nemico (Giocatore* giocatore);

//funzioni per crediti()
static void registra_vincitore(Giocatore* giocatore);
static char* copia_nome(const char* sorgente);

//variabili per imposta_gioco()
boolean impostato = F;
boolean counter_undi = F;
boolean counter_demotorzone = F;
unsigned short num_giocatori = 0;
Giocatore* giocatori[4];
Zona_mondoreale* prima_zona_mondoreale = NULL;
Zona_soprasotto* prima_zona_soprasotto = NULL;
Zona_mondoreale* ultima_zona_mondoreale = NULL;
Zona_soprasotto* ultima_zona_soprasotto = NULL;
unsigned short zone_create = 0;

//variabili per gioca()
unsigned short turni = 1;
unsigned short giocatori_morti = 0;

void imposta_gioco(){
  time_t t;
  srand((unsigned)time(&t));

  printf ("Inizio impostazione del gioco creazione dei presonaggi\n\n");
    creazione_giocatori();
  printf ("Personaggi creati, adesso è il momento della creazione della mappa\n\n");
    menu_impostazione_mappa();
}

void gioca(){
  time_t t;
  srand((unsigned)time(&t));
//Verifica se il gioco è impostato
    if (!impostato){
        printf ("Il gioco non è stato ancora impostato! Impostarlo prima di iniziare a giocare!\n");
        return;
    }
    printf ("Gioco iniziato!!\n\n");

     for(int i = 0; i < num_giocatori; i++) {
    giocatori[i] -> pos_mondoreale = prima_zona_mondoreale;
    giocatori[i] -> pos_soprasotto = prima_zona_soprasotto;
    giocatori[i] -> mondo = 0;
  }
//Inizio del gioco
  unsigned short ordine_giocatori[num_giocatori];
  
  do {
    genera_turni_random(ordine_giocatori);

//Saltiamo i giocatori deallocati per la sconfitta
    for(int i = 0; i < num_giocatori && counter_demotorzone; i++) {
        if(giocatori[ordine_giocatori[i]] == NULL) {
          continue;
        }
        
//Menu delle azioni possibili dal giocatore
      unsigned short scelta;
      boolean movimento = F;
      boolean turno_terminato = F;
      do {
        scelta = 11;
        printf("\nIl turno di %s:\n", giocatori[ordine_giocatori[i]] -> nome_giocatore);
        printf("\t0. Avanza nella zona successiva\n");
        printf("\t1. Indietreggia nella zona precedente\n");
        printf("\t2. Cambia mondo\n");
        printf("\t3. Combatti\n");
        printf("\t4. Stampa le caratteristiche del giocatore\n");
        printf("\t5. Stampa le caratteristiche della zona in cui ti trovi\n");
        printf("\t6. Raccogli oggetto\n");
        printf("\t7. Utilizza oggetto\n");
        printf("\t8. Passa il turno al prossimo giocatore\n");
        printf(">> ");
        scanf("%hu", &scelta);
        svuotabuffer();

        switch(scelta) {
          case 0:
            avanza (giocatori[ordine_giocatori[i]], &movimento);
            break;
          case 1:
            indietreggia (giocatori[ordine_giocatori[i]], &movimento);
            break;
          case 2:
            cambia_mondo (giocatori[ordine_giocatori[i]], &movimento);
            break;
          case 3:
            combatti (giocatori[ordine_giocatori[i]]);
            break;
          case 4:
            stampa_giocatore (giocatori[ordine_giocatori[i]]);
            break;
          case 5:
            stampa_zona_attuale (giocatori[ordine_giocatori[i]]);
            break;
          case 6:
            raccogli_oggetto (giocatori[ordine_giocatori[i]]);
            break;
          case 7:
            utilizza_oggetto (giocatori[ordine_giocatori[i]]);
            break;
          case 8:
            passa(giocatori[ordine_giocatori[i]], &turno_terminato);
            break;       
      } 
    } while(!turno_terminato && giocatori[ordine_giocatori[i]] != NULL && counter_demotorzone);
    turni++;
    }
 } while(counter_demotorzone && num_giocatori != giocatori_morti);
  printf("Il gioco è terminato!\n");

//deallocazione della memoria e reset delle variabili a gioco terminato
  for (int i = 0; i < num_giocatori; i++) {
    if (giocatori[i] != NULL){
    free(giocatori[i]);
    giocatori[i] = NULL;
  }
}
  turni = 1;
  giocatori_morti = 0;
  counter_demotorzone = F;
  counter_undi = F;
 cancella_mappa();
 impostato = F;
 num_giocatori = 0;
}

static void menu_impostazione_mappa() {
  unsigned short scelta = 10;

  do {
    printf("\nIl menu di impostazione della mappa:\n");
    printf("\t0. Genera la mappa\n");
    printf("\t1. Inserisci una nuova zona\n");
    printf("\t2. Cancella una zona già esistente\n");
    printf("\t3. Stampa la mappa di gioco\n");
    printf("\t4. Stampa una zona della mappa\n");
    printf("\t5. Uscire dall'impostazione della mappa\n");

    printf(">> ");
    scanf("%hu", &scelta);
    svuotabuffer();

    switch(scelta) {
      case 0:
    genera_mappa(); 
        break;
      case 1:
    inserisci_zona();
        break;
      case 2:
    canc_zona();
        break;
      case 3:
    stampa_mappa();
        break;
      case 4:
    stampa_zona();
        break;
      case 5:
    chiudi_mappa();
        if(!impostato) 
         scelta = 6;
        break;  
      default:
        printf("Il comando non riconosciuto\n");
    }
  } while(scelta != 5 );
}

static void genera_mappa (){
    time_t t;
  srand((unsigned)time(&t));
counter_demotorzone = 0;
//Cancelliamo tutte le zone precedentemente create se presenti
if (zone_create != 0){
      cancella_mappa();
  }
//Creazione della prima zona della mappa
    Zona_mondoreale* nuova_zona_mondoreale = (Zona_mondoreale*) malloc(sizeof(Zona_mondoreale));
    Zona_soprasotto* nuova_zona_soprasotto = (Zona_soprasotto*) malloc(sizeof(Zona_soprasotto));
    nuova_zona_mondoreale -> indietro = NULL;
    nuova_zona_soprasotto -> indietro = NULL;
    nuova_zona_mondoreale -> avanti = NULL;
    nuova_zona_soprasotto -> avanti = NULL;
    nuova_zona_mondoreale -> tipo = rand() % 10;
    nuova_zona_soprasotto -> tipo = nuova_zona_mondoreale -> tipo;

    nuova_zona_mondoreale -> oggetto = rand() % 5;

unsigned short possibilita_mr = rand() % 3;
unsigned short possibilita_ss = rand() % 3;

   nuova_zona_mondoreale -> nemico_zona = genera_nemico_mondoreale(nuova_zona_mondoreale, possibilita_mr);
   nuova_zona_soprasotto -> nemico_zona = genera_nemico_soprasotto(nuova_zona_soprasotto, possibilita_ss);
  
nuova_zona_mondoreale -> link_soprasotto = nuova_zona_soprasotto;
nuova_zona_soprasotto -> link_mondoreale = nuova_zona_mondoreale;
prima_zona_mondoreale = ultima_zona_mondoreale = nuova_zona_mondoreale;
prima_zona_soprasotto = ultima_zona_soprasotto = nuova_zona_soprasotto;
zone_create++;

//Ciclo per la creazione delle restanti zone
for (int q = 1 ; q < 15; q++){   
    Zona_mondoreale* nuova_zona_mondoreale = (Zona_mondoreale*) malloc(sizeof(Zona_mondoreale));
    Zona_soprasotto* nuova_zona_soprasotto = (Zona_soprasotto*) malloc(sizeof(Zona_soprasotto));
    nuova_zona_mondoreale -> indietro = ultima_zona_mondoreale;
    nuova_zona_soprasotto -> indietro = ultima_zona_soprasotto;    
    nuova_zona_mondoreale -> tipo = rand() % 9;
    nuova_zona_soprasotto -> tipo = nuova_zona_mondoreale -> tipo;

    nuova_zona_mondoreale -> oggetto = rand() % 4;
  possibilita_mr = rand() % 3;
  possibilita_ss = rand() % 3;
  nuova_zona_mondoreale -> nemico_zona = genera_nemico_mondoreale(nuova_zona_mondoreale, possibilita_mr);
  nuova_zona_soprasotto -> nemico_zona = genera_nemico_soprasotto(nuova_zona_soprasotto, possibilita_ss);

ultima_zona_mondoreale -> avanti = nuova_zona_mondoreale;
ultima_zona_soprasotto -> avanti = nuova_zona_soprasotto;

nuova_zona_mondoreale -> link_soprasotto = nuova_zona_soprasotto;
nuova_zona_soprasotto -> link_mondoreale = nuova_zona_mondoreale;
ultima_zona_mondoreale = nuova_zona_mondoreale;
ultima_zona_soprasotto = nuova_zona_soprasotto;
zone_create++;
}

ultima_zona_mondoreale -> avanti = prima_zona_mondoreale;
ultima_zona_soprasotto -> avanti = prima_zona_soprasotto;
prima_zona_mondoreale -> indietro = ultima_zona_mondoreale;
prima_zona_soprasotto -> indietro = ultima_zona_soprasotto;

if (counter_demotorzone == F){
  possibilita_ss = 2;
    ultima_zona_soprasotto -> nemico_zona = genera_nemico_soprasotto(ultima_zona_soprasotto, possibilita_ss);
}
printf ("Nuova mappa generata con successo!!\n");
impostato = T;
}

static void inserisci_zona(){
time_t t;
srand((unsigned)time(&t));

unsigned short nuova = 0;
do {
printf ("In quale posizione vuoi inserire la zona?(La prima posizione è 0. Al momento hai %hu zone.)\n", zone_create);
printf (">>");
scanf ("%hu", &nuova);
svuotabuffer();
if (nuova > zone_create){
    printf ("Hai inserito un numero superiore alle zone create, riprova!\n");
}
} while (nuova > zone_create);

Zona_mondoreale* nuova_zona_mondoreale = (Zona_mondoreale*) malloc(sizeof(Zona_mondoreale));
Zona_soprasotto* nuova_zona_soprasotto = (Zona_soprasotto*) malloc(sizeof(Zona_soprasotto));
    nuova_zona_mondoreale -> indietro = NULL;
    nuova_zona_soprasotto -> indietro = NULL;
    nuova_zona_mondoreale -> avanti = NULL;
    nuova_zona_soprasotto -> avanti = NULL;
    nuova_zona_mondoreale -> tipo = rand() % 9;
    nuova_zona_soprasotto -> tipo = nuova_zona_mondoreale -> tipo;

unsigned short tipo_ogg = 0;
do{
printf ("Quale oggetto vorresti che si trovasse in questa zona del mondo reale?\n");
printf ("\t0. Nessun oggetto\n");
printf ("\t1. Bicicletta\n");
printf ("\t2. Maglietta Fuocoinferno\n");
printf ("\t3. Bussola\n");
printf ("\t4. Schitarrata metallica\n");
printf (">>");
scanf ("%hu", &tipo_ogg);
svuotabuffer();

if (tipo_ogg <= 4){
    nuova_zona_mondoreale -> oggetto = tipo_ogg;
} else {
        printf ("Comando inserito non valido!\n");
    }
} while(tipo_ogg > 4);

unsigned short tipo_nem = 0;
do{
printf ("Quale nemico vorresti che si trovasse in questa zona del mondo reale?\n");
printf ("\t.0 Nessun nemico\n");
printf ("\t.1 Democane\n");
printf ("\t.2 Billi\n");
printf (">>");
scanf ("%hu", &tipo_nem);
svuotabuffer();

if (tipo_nem <= 2){
    nuova_zona_mondoreale -> nemico_zona = genera_nemico_mondoreale (nuova_zona_mondoreale, tipo_nem);
} else {
        printf ("Comando inserito non valido!\n");
    }
} while(tipo_nem > 2);

if (counter_demotorzone == F){
do {
printf ("Quale nemico vorresti che si trovasse in questa zona del soprasotto?\n");
printf ("\t.0 Nessun nemico\n");
printf ("\t.1 Democane\n");
printf ("\t.2 Demotorzone\n");
printf (">>");
scanf ("%hu", &tipo_nem);
svuotabuffer();

if (tipo_nem <= 2){
    nuova_zona_soprasotto -> nemico_zona = genera_nemico_soprasotto (nuova_zona_soprasotto, tipo_nem);
} else {
        printf ("Comando inserito non valido!\n");
    }
} while(tipo_nem > 2);
} else {
do{
printf ("Quale nemico vorresti che si trovasse in questa zona del soprasotto?\n");
printf ("\t.0 Nessun nemico\n");
printf ("\t.1 Democane\n");
printf (">>");
scanf ("%hu", &tipo_nem);
svuotabuffer();

if (tipo_nem <= 1){
    nuova_zona_soprasotto -> nemico_zona = genera_nemico_soprasotto (nuova_zona_soprasotto, tipo_nem);
} else {
        printf ("Comando inserito non valido!\n");
    }
} while(tipo_nem > 1);
}  
    
nuova_zona_mondoreale -> link_soprasotto = nuova_zona_soprasotto;
nuova_zona_soprasotto -> link_mondoreale = nuova_zona_mondoreale;

//Se la mappa è vuota
if (zone_create == 0) {
    prima_zona_mondoreale = ultima_zona_mondoreale = nuova_zona_mondoreale;
    prima_zona_soprasotto = ultima_zona_soprasotto = nuova_zona_soprasotto;
    ultima_zona_mondoreale -> avanti = prima_zona_mondoreale;
    ultima_zona_soprasotto -> avanti = prima_zona_soprasotto;
    prima_zona_mondoreale -> indietro = ultima_zona_mondoreale;
    prima_zona_soprasotto -> indietro = ultima_zona_soprasotto;
} else if (nuova == 1 && zone_create == 1){//Se la mappa ha una sola zona e vogliamo inserirla in seconda posizione
    prima_zona_mondoreale -> avanti = nuova_zona_mondoreale;
    prima_zona_soprasotto -> avanti = nuova_zona_soprasotto;
    nuova_zona_mondoreale -> indietro = prima_zona_mondoreale;
    nuova_zona_soprasotto -> indietro = prima_zona_soprasotto;
    ultima_zona_mondoreale = nuova_zona_mondoreale;
    ultima_zona_soprasotto = nuova_zona_soprasotto;
    ultima_zona_mondoreale -> avanti = prima_zona_mondoreale;
    ultima_zona_soprasotto -> avanti = prima_zona_soprasotto;
    prima_zona_mondoreale -> indietro = ultima_zona_mondoreale;
    prima_zona_soprasotto -> indietro = ultima_zona_soprasotto;
} else if (nuova == 0){//Se vogliamo inserirla in prima posizione
    nuova_zona_mondoreale -> avanti = prima_zona_mondoreale;
    nuova_zona_soprasotto -> avanti = prima_zona_soprasotto;
    prima_zona_mondoreale -> indietro = nuova_zona_mondoreale;
    prima_zona_soprasotto -> indietro = nuova_zona_soprasotto;
    prima_zona_mondoreale = nuova_zona_mondoreale;
    prima_zona_soprasotto = nuova_zona_soprasotto;
    ultima_zona_mondoreale -> avanti = prima_zona_mondoreale;
    ultima_zona_soprasotto -> avanti = prima_zona_soprasotto;
    prima_zona_mondoreale -> indietro = ultima_zona_mondoreale;
    prima_zona_soprasotto -> indietro = ultima_zona_soprasotto;
} else if (nuova < zone_create){//Se vogliamo inserire la zona nel mezzo
    Zona_mondoreale* zona_mondoreale_precedente_della_zona_da_inserire = prima_zona_mondoreale;
    Zona_soprasotto* zona_soprasotto_precedente_della_zona_da_inserire = prima_zona_soprasotto;
    boolean inserita = F;
for (int r = 1; nuova < zone_create && !inserita; r++){
    if (r == nuova) {
        nuova_zona_mondoreale -> indietro = zona_mondoreale_precedente_della_zona_da_inserire;
        nuova_zona_soprasotto -> indietro = zona_soprasotto_precedente_della_zona_da_inserire;
        nuova_zona_mondoreale -> avanti = zona_mondoreale_precedente_della_zona_da_inserire -> avanti;
        nuova_zona_soprasotto -> avanti = zona_soprasotto_precedente_della_zona_da_inserire -> avanti;
        zona_mondoreale_precedente_della_zona_da_inserire -> avanti = nuova_zona_mondoreale;
        zona_soprasotto_precedente_della_zona_da_inserire -> avanti = nuova_zona_soprasotto;
        nuova_zona_mondoreale -> avanti -> indietro = nuova_zona_mondoreale;
        nuova_zona_soprasotto -> avanti -> indietro = nuova_zona_soprasotto;
        inserita = T;
}else {
zona_mondoreale_precedente_della_zona_da_inserire = zona_mondoreale_precedente_della_zona_da_inserire -> avanti;
zona_soprasotto_precedente_della_zona_da_inserire = zona_soprasotto_precedente_della_zona_da_inserire -> avanti;
}
}
} else if (nuova == zone_create){//Se vogliamo inserire la zona all'ultimo posto
    nuova_zona_mondoreale -> indietro = ultima_zona_mondoreale;
    nuova_zona_soprasotto -> indietro = ultima_zona_soprasotto;
    ultima_zona_mondoreale -> avanti = nuova_zona_mondoreale;
    ultima_zona_soprasotto -> avanti = nuova_zona_soprasotto;
    ultima_zona_mondoreale = nuova_zona_mondoreale;
    ultima_zona_soprasotto = nuova_zona_soprasotto;
    ultima_zona_mondoreale -> avanti = prima_zona_mondoreale;
    ultima_zona_soprasotto -> avanti = prima_zona_soprasotto;
    prima_zona_mondoreale -> indietro = ultima_zona_mondoreale;
    prima_zona_soprasotto -> indietro = ultima_zona_soprasotto;
}
zone_create++;
printf ("Una nuova zona inserita con successo in posizione %hu con successo! Adesso la mappa ha %hu zone.\n", nuova, zone_create);
}

static void canc_zona(){
if(zone_create == 0) {
    printf("Non ci sono le zone da cancellare nella mappa!\n");
    return;
  }
  unsigned short posizione = 0;
  
  printf("Suggerimento: la prima posizione è 0; il numero delle zone nella mappa è %hu.\n", zone_create);

  do {
    printf("Inserisci la posizione della zona che vuoi cancellare (un numero minore di numero delle zone): \n");
    printf (">>");
    scanf("%hu", &posizione);
    svuotabuffer();
  } while(posizione >= zone_create);

  if(zone_create == 1) {
    free(prima_zona_mondoreale -> nemico_zona);
    free(prima_zona_soprasotto -> nemico_zona);
    free(prima_zona_mondoreale);
    free (prima_zona_soprasotto);
    prima_zona_mondoreale = ultima_zona_mondoreale = NULL;
    prima_zona_soprasotto = ultima_zona_soprasotto = NULL;
    counter_demotorzone = F;

  } else if(posizione == 0) { //Se vogliamo cancellare la prima zona

    Zona_mondoreale* zona_mondoreale_da_modificare = prima_zona_mondoreale -> avanti;
    Zona_soprasotto* zona_soprasotto_da_modificare = prima_zona_soprasotto -> avanti;
    zona_mondoreale_da_modificare -> indietro = NULL;
    zona_soprasotto_da_modificare -> indietro = NULL;
    ultima_zona_mondoreale -> avanti = NULL;
    ultima_zona_soprasotto -> avanti = NULL;
    if (prima_zona_soprasotto -> tipo_nemico == demotorzone){
      counter_demotorzone = F;
    }
    free(prima_zona_mondoreale -> nemico_zona);
    free(prima_zona_soprasotto -> nemico_zona);
    free(prima_zona_mondoreale);
    free(prima_zona_soprasotto);
    prima_zona_mondoreale = zona_mondoreale_da_modificare;
    prima_zona_soprasotto = zona_soprasotto_da_modificare;

    ultima_zona_mondoreale -> avanti = prima_zona_mondoreale;
    ultima_zona_soprasotto -> avanti = prima_zona_soprasotto;
    prima_zona_mondoreale -> indietro = ultima_zona_mondoreale;
    prima_zona_soprasotto -> indietro = ultima_zona_soprasotto;

//Se vogliamo cancellare una zona in mezzo
  } else if(posizione < zone_create - 1) { 
    Zona_mondoreale* zona_mondoreale_da_cancellare = prima_zona_mondoreale -> avanti;
    Zona_soprasotto* zona_soprasotto_da_cancellare = prima_zona_soprasotto -> avanti;

    for(int i = 1; i <= posizione; i++) {
      if(i == posizione) {
        zona_mondoreale_da_cancellare -> indietro -> avanti = zona_mondoreale_da_cancellare -> avanti; 
        zona_soprasotto_da_cancellare -> indietro -> avanti = zona_soprasotto_da_cancellare -> avanti; 
        zona_mondoreale_da_cancellare -> avanti-> indietro = zona_mondoreale_da_cancellare -> indietro;
        zona_soprasotto_da_cancellare -> avanti-> indietro = zona_soprasotto_da_cancellare -> indietro;
        if (zona_soprasotto_da_cancellare -> tipo_nemico == demotorzone){
          counter_demotorzone = F;
        }
        free(zona_mondoreale_da_cancellare -> nemico_zona);
        free(zona_soprasotto_da_cancellare -> nemico_zona);       
        free(zona_mondoreale_da_cancellare); 
        free(zona_soprasotto_da_cancellare);
        zona_mondoreale_da_cancellare = NULL;
        zona_soprasotto_da_cancellare = NULL;
      } else { //Se non è la posizione scelta
        zona_mondoreale_da_cancellare = zona_mondoreale_da_cancellare -> avanti; 
        zona_soprasotto_da_cancellare = zona_soprasotto_da_cancellare -> avanti;
      }
    }
  } else if(posizione == (zone_create - 1)) { //Se vogliamo cancellare l'ultima zona
    Zona_mondoreale* ptemp_mondoreale = ultima_zona_mondoreale -> indietro;
    Zona_soprasotto* ptemp_soprasotto = ultima_zona_soprasotto -> indietro;
    ptemp_mondoreale -> avanti = NULL;
    ptemp_soprasotto -> avanti = NULL;
    prima_zona_mondoreale -> indietro = NULL;
    prima_zona_soprasotto -> indietro = NULL;
    if (ultima_zona_soprasotto -> tipo_nemico == demotorzone){
      counter_demotorzone = F;
    }
    free(ultima_zona_mondoreale -> nemico_zona);
    free(ultima_zona_soprasotto -> nemico_zona);
    free(ultima_zona_mondoreale);
    free(ultima_zona_soprasotto);
    ultima_zona_mondoreale = ptemp_mondoreale;
    ultima_zona_soprasotto = ptemp_soprasotto;
    ultima_zona_mondoreale -> avanti = prima_zona_mondoreale;
    ultima_zona_soprasotto -> avanti = prima_zona_soprasotto;
    prima_zona_mondoreale -> indietro = ultima_zona_mondoreale;
    prima_zona_soprasotto -> indietro = ultima_zona_soprasotto;
  }
  zone_create--;
  printf("La zona nella posizione %hu viene cancellato con successo! Ora la mappa contiene %hu zone.\n", posizione, zone_create);
}

static void cancella_mappa() {
  Zona_mondoreale* zona_mondoreale_da_cancellare = prima_zona_mondoreale;
  Zona_soprasotto* zona_soprasotto_da_cancellare = prima_zona_soprasotto;
  Zona_mondoreale* zona_mondoreale_successiva_da_cancellare;
  Zona_soprasotto* zona_soprasotto_successiva_da_cancellare;
  unsigned short zone_da_cancellare = zone_create;
for (int i = 0; i < zone_da_cancellare; i++) {
    zona_mondoreale_successiva_da_cancellare = zona_mondoreale_da_cancellare -> avanti;
    zona_soprasotto_successiva_da_cancellare = zona_soprasotto_da_cancellare -> avanti;
  //Controlliamo che il puntatore punti ad un nemico prima di liberare la memoria
    if (zona_mondoreale_da_cancellare -> nemico_zona != NULL){
      free(zona_mondoreale_da_cancellare -> nemico_zona);
      zona_mondoreale_da_cancellare -> nemico_zona = NULL;
    }
    if (zona_soprasotto_da_cancellare -> nemico_zona != NULL){
        free(zona_soprasotto_da_cancellare -> nemico_zona);
        zona_soprasotto_da_cancellare -> nemico_zona = NULL;
    }
    free(zona_mondoreale_da_cancellare);
    free(zona_soprasotto_da_cancellare);
    zona_mondoreale_da_cancellare = zona_mondoreale_successiva_da_cancellare;
    zona_soprasotto_da_cancellare = zona_soprasotto_successiva_da_cancellare;
    zone_create--;
  }
  prima_zona_mondoreale = ultima_zona_mondoreale = NULL;
  prima_zona_soprasotto = ultima_zona_soprasotto = NULL;
impostato = F;
counter_demotorzone = F;
}

static void stampa_mappa() {
  unsigned short opzione = 0;
  do{
  printf ("Quale mappa vorresti vedere?");
  printf ("\t1. Mondo reale");
  printf ("\t2. Soprasotto");
  printf (">>");
  scanf ("%hu", &opzione);
  svuotabuffer();
  if (opzione > 2 || opzione < 1){
    printf ("Comando inserito non valido, riprova!\n");
  }
  } while (opzione > 2);

  if(zone_create == 0) {
    printf("La mappa è vuota!\n");
    return;
  }
  unsigned short posizione = 1;
  switch (opzione)
  {
  case 1:
    Zona_mondoreale* zona_mondoreale_da_stampare = prima_zona_mondoreale;
    for (int i = 0; i < zone_create; i++) {
      printf("La %hu° zona della mappa:\n", posizione);
      printf("\tTipo: %s\n", verifica_tipo_zona(zona_mondoreale_da_stampare -> tipo));
      printf("\tOggetto: %s\n", verifica_tipo_oggetto(zona_mondoreale_da_stampare));
      printf("\tNemico nel mondo reale: %s\n",  verifica_tipo_nemico_mr(zona_mondoreale_da_stampare)); 
      zona_mondoreale_da_stampare = zona_mondoreale_da_stampare -> avanti;
      posizione++;
      }
      break;
  
  case 2:
    Zona_soprasotto* zona_soprasotto_da_stampare = prima_zona_soprasotto;  
    for (int i = 0; i < zone_create; i++) {
      printf("La %hu° zona della mappa:\n", posizione);
      printf("\tTipo: %s\n", verifica_tipo_zona(zona_soprasotto_da_stampare -> tipo));
      printf("\tNemico nel soprasotto: %s\n", verifica_tipo_nemico_ss(zona_soprasotto_da_stampare));
      zona_soprasotto_da_stampare = zona_soprasotto_da_stampare -> avanti;  
      posizione++;  
      }
    break;
  }
}

static void stampa_zona(){
if(zone_create == 0) {
    printf("La mappa è vuota!\n");
    return;
  }
  unsigned short stampa = 0;
do {
printf ("Di quale zona vuoi avere informazioni? (Al momento hai %hu zone)\n", zone_create);
printf (">>");
scanf ("%hu", &stampa);
svuotabuffer();
if (stampa > zone_create || stampa == 0){
    printf ("Hai inserito un numero non valido, riprova!\n");
}
} while (stampa > zone_create || stampa == 0);

Zona_mondoreale* zona_mondoreale_da_stampare = prima_zona_mondoreale;
Zona_soprasotto* zona_soprasotto_da_stampare = prima_zona_soprasotto;
for (int i = 0; i < (stampa-1); i++) {
  zona_mondoreale_da_stampare = zona_mondoreale_da_stampare -> avanti;
  zona_soprasotto_da_stampare = zona_soprasotto_da_stampare -> avanti;
} 
printf("La %hu° zona della mappa:\n", stampa);
printf("\tTipo: %s\n", verifica_tipo_zona(zona_mondoreale_da_stampare -> tipo));
printf("\tOggetto: %s\n", verifica_tipo_oggetto(zona_mondoreale_da_stampare));
printf("\tNemico nel mondo reale: %s\n",  verifica_tipo_nemico_mr(zona_mondoreale_da_stampare));
printf("\tNemico nel soprasotto: %s\n", verifica_tipo_nemico_ss(zona_soprasotto_da_stampare)); 

}

static void chiudi_mappa(){
  if (zone_create < 15){
    printf ("\nIl numero di zone che hai creato non è sufficiente (15), hai solo %hu zone.\n", zone_create);
    impostato = F;
  }
  if (counter_demotorzone == F){
    printf ("\nNon hai inserito neanche un Demotorzone, inseriscine uno prima di uscire!\n");
    impostato = F;
  }
  if (zone_create >= 15 && counter_demotorzone == T){
    impostato = T;
    printf ("\nComplimenti hai completato la generazione della mappa con successo!\n");
  }
}

static void stampa_giocatore(Giocatore* giocatore){
  printf ("\tINFO GIOCATORE\n");
  printf("Giocatore %s:\n", giocatore -> nome_giocatore);
  printf("\tAttacco psichico: %hu / Difesa psichica: %hu / Fortuna: %hu\n", giocatore -> attacco_psichico, giocatore-> difesa_psichica, giocatore -> fortuna);
  printf ("Oggetti nello zaino:\n");
  for (int i = 0; i < 3; i++){
    printf ("\t%d. %s\n", i+1, verifica_zaino(giocatore -> zaino[i]));
  }
}

static char* verifica_tipo_oggetto(Zona_mondoreale* zona_mondoreale){
    switch (zona_mondoreale -> oggetto) {
    case 0: return "Nessun oggetto";
    case 1: return "Bicicletta";
    case 2: return "Maglietta fuocoinferno";
    case 3: return "Bussola";
    case 4: return "Schitarrata metallica";
  }
  return "";
}

static char* verifica_tipo_zona(enum Tipo_zona t){
switch (t) {
    case 0: return "Bosco";
    case 1: return "Scuola";
    case 2: return "Laboratorio";
    case 3: return "Caverna";
    case 4: return "Strada";
    case 5: return "Giardino";
    case 6: return "Supermercato";
    case 7: return "Centrale elettrica";
    case 8: return "Deposito abbandonato";
    case 9: return "Stazione di polizia";
  }
  return "";
}

static char* verifica_tipo_nemico_mr(Zona_mondoreale* zona_mondoreale){
  switch (zona_mondoreale -> tipo_nemico) {
    case 0: return "Nessun nemico";
    case 1: return "Billi";
    case 2: return "Democane";
    case 3: return "Demotorzone";
  }
  return "";
}

static char* verifica_tipo_nemico_ss(Zona_soprasotto* zona_soprasotto){
  switch (zona_soprasotto -> tipo_nemico) {
    case 0: return "Nessun nemico";
    case 1: return "Billi";
    case 2: return "Democane";
    case 3: return "IL DEMOTORZONE";
  }
  return "";
}

static void creazione_giocatori(){
    time_t t;
    srand((unsigned)time(&t));

       do {
        printf ("Inserisci il numero dei giocatori (da 1 a 4):\n");
        scanf ("%hu", &num_giocatori);
        svuotabuffer();
        if (num_giocatori < 1 || num_giocatori > 4){
            printf ("Numero di giocatori inserito non valido!\n");
        } 
    } while (num_giocatori < 1 || num_giocatori > 4);
    printf ("\n");

    for (int i = 0; i < 4; i++){
      if (i < num_giocatori){
      giocatori[i] = (Giocatore*) (malloc(sizeof(Giocatore)));

      printf ("Benvenuto giocatore %d inserisci il tuo nome (max 19 caratteri):\n", i+1);
      do {
        fgets(giocatori[i] -> nome_giocatore, 20, stdin);
        giocatori[i] -> nome_giocatore[strcspn(giocatori[i] -> nome_giocatore, "\n")] = 0;
        if (strcmp(giocatori[i] -> nome_giocatore, "") == 0)
          printf("Campo nome vuoto, inserire un nome!!\n");
      } while (strcmp(giocatori[i] -> nome_giocatore, "") == 0);

    giocatori[i]->attacco_psichico = (rand() % 20) + 1;
    giocatori[i]->difesa_psichica = (rand() % 20) + 1;
    giocatori[i]->fortuna = (rand() % 20) + 1;
    giocatori[i] -> mondo = 0;
    giocatori[i] -> pos_mondoreale = NULL;
    giocatori[i] -> pos_soprasotto = NULL;

    unsigned short modifica = 0;
    do
    {
        printf ("Vuoi modificare le tue statistiche?\n");
    printf ("1) Attacco +3, Difesa -3\n");
    printf ("2) Difesa +3, Attacco -3\n");
    printf ("3) Non voglio modificare le statistiche\n");
    printf (">>");
    scanf ("%hu", &modifica);
    svuotabuffer();
    } while (modifica < 1 || modifica > 3);
    
    switch (modifica)
    {
    case 1:
        giocatori[i] -> attacco_psichico += 3;
        if (giocatori[i] -> difesa_psichica <= 3){
        giocatori[i] -> difesa_psichica = 1;
    } else {
        giocatori[i] -> difesa_psichica -= 3;
    }
        break;

    case 2:
        if (giocatori[i] -> attacco_psichico <= 3){
            giocatori[i] -> attacco_psichico = 1;
        } else {
        giocatori[i] -> attacco_psichico -= 3;
    }
        giocatori[i] -> difesa_psichica += 3;
        break;
    
    case 3:
        break;
    }
    for (int r = 0; r < 3 ; r++){
      giocatori[i] -> zaino[r] = 0;
    }
    if (counter_undi == F){
    unsigned short undi = 0;
    do {
    printf ("Vuoi che il tuo personaggio diventi UndiciVirgolaCinque?\n");
    printf ("1) Si\n");
    printf ("2) No\n");
    printf (">>");
    scanf ("%hu", &undi);
    svuotabuffer();
    } while (undi < 1 || undi > 2);
    switch (undi) {
    case 1:
        strcpy (giocatori[i] -> nome_giocatore, "UndiciVirgolaCinque");
        giocatori[i] -> difesa_psichica += 4;
        giocatori[i] -> attacco_psichico += 4;
        if (giocatori[i] -> fortuna <= 7){
            giocatori[i] -> fortuna = 1;
        }
        else {
            giocatori[i] -> fortuna -= 7;
        }
        counter_undi = T;
        break;
    
    case 2:
        break;
    }
}
for (int r = 0; r < 3; r++){
    giocatori[i] -> zaino[r] = 0;
}
}   
else {
    giocatori[i] = NULL;
}
}
}

static void genera_turni_random (unsigned short ordine_giocatori[]) {
  time_t t;
  srand((unsigned)time(&t));
//Generiamo i turni in modo casuale evitando che venga ripetuto un giocatore 
  for (int i = 0; i < num_giocatori; i++) {
        boolean duplicato;
        unsigned short candidato;

        do {
            duplicato = F;
            candidato = rand() % num_giocatori;

            for (int j = 0; j < i; j++) {
                if (ordine_giocatori[j] == candidato) {
                    duplicato = T;
                    break;
                }
            }
        } while (duplicato);
        ordine_giocatori[i] = candidato;
    }
}

static void avanza(Giocatore* giocatore, boolean* movimento){
//Il giocatore avanza se non si è già mosso o in assenza di nemici
  if (!*movimento && !verifica_presenza_nemico(giocatore)){
    printf ("Procedi verso la zona successiva\n");
  if (giocatore -> mondo == 0){
    giocatore-> pos_mondoreale = giocatore -> pos_mondoreale -> avanti;
  } else {
    giocatore -> pos_soprasotto = giocatore -> pos_soprasotto -> avanti;
  }
*movimento = T;
} else {
  printf ("Non puoi andare più avanti per ora!\n");
 }
}

static void indietreggia (Giocatore* giocatore, boolean* movimento){
//Il giocatore indietreggia se non si è già mosso o in assenza di nemici
  if (!*movimento && !verifica_presenza_nemico(giocatore)){
    printf ("Torni indietro nella zona precedente\n");
  if (giocatore -> mondo == 0){
    giocatore-> pos_mondoreale = giocatore -> pos_mondoreale -> indietro;
  } else {
    giocatore -> pos_soprasotto = giocatore -> pos_soprasotto -> indietro;
  }
*movimento = T;
} else {
  printf ("Non puoi tornare indietro per ora!\n");
 }
}

static void cambia_mondo (Giocatore* giocatore, boolean* movimento){
time_t t;
srand((unsigned)time(&t));
//Il giocatore va nel soprasotto se non si è già mosso o in assenza di nemici
if (giocatore -> mondo == 0 && (*movimento == T || verifica_presenza_nemico (giocatore) == T)){
    printf ("Adesso non puoi andare nel Soprasotto\n");
    return;
  }
if (giocatore -> mondo == 0 && *movimento == F && verifica_presenza_nemico(giocatore) == F){
  printf ("Si è aperto un portale che ti porta nel Soprasotto!");
  giocatore -> mondo = 1;
  giocatore -> pos_soprasotto = giocatore -> pos_mondoreale -> link_soprasotto;
  *movimento = T;
  return; 

} else if (giocatore -> mondo == 1 ){ //Il giocatore torna nel mondo reale se riesce nel lancio 
  unsigned short lancio_fortuna = 0;
  lancio_fortuna = (rand() % 20) + 1;
  if (giocatore -> fortuna > lancio_fortuna){
    printf ("Sei riuscito a tornare nel mondo reale!\n");
    giocatore -> mondo = 0;
    giocatore -> pos_mondoreale = giocatore -> pos_soprasotto -> link_mondoreale;
  }else {
    printf ("Il portale di ritorno non si apre... Sei ancora intrappolato nel Soprasotto\n");
  }
}
}

static void combatti (Giocatore* giocatore){
if (giocatore -> mondo == 0){
  if (giocatore -> pos_mondoreale -> presenza_nemico == T){
    menu_combattimento (giocatore);
  } else {
    printf ("Non ci sono nemici in questa zona!\n");
    return;
  }
} else if (giocatore -> mondo == 1){
  if (giocatore -> pos_soprasotto -> presenza_nemico == T){
    menu_combattimento(giocatore);
  } else {
    printf ("Non ci sono nemici in questa zona!\n");
    return;
  }
}
}

static Nemico_zona* genera_nemico_mondoreale(Zona_mondoreale* zona_mr, unsigned short possibilita){
Nemico_zona* nemico_zona;
 if (possibilita == 0){
  zona_mr -> presenza_nemico = F;
  zona_mr -> tipo_nemico = 0;
  return NULL;
 } else if (possibilita == 1){
  nemico_zona = (Nemico_zona*) (malloc(sizeof(Nemico_zona)));
    strcpy(nemico_zona -> nome_nemico, "Democane");
      nemico_zona -> attacco_psichico = 5;
      nemico_zona -> difesa_psichica = 5;
      nemico_zona -> fortuna = 3;
      zona_mr -> tipo_nemico = 2;
  } else if (possibilita == 2){
    nemico_zona = (Nemico_zona*) (malloc(sizeof(Nemico_zona)));
    strcpy(nemico_zona -> nome_nemico, "Billi");
      nemico_zona -> attacco_psichico = 7;
      nemico_zona -> difesa_psichica = 7;
      nemico_zona -> fortuna = 5;
      zona_mr -> tipo_nemico = 1;
 }
    
zona_mr -> presenza_nemico = T; 
return nemico_zona;
}

static Nemico_zona* genera_nemico_soprasotto(Zona_soprasotto* zona_ss, unsigned short possibilita){
Nemico_zona* nemico_zona;

 if (possibilita == 0){
  zona_ss -> presenza_nemico = F;
  zona_ss -> tipo_nemico = 0;
  return NULL;
 } else if (possibilita == 1){
  nemico_zona = (Nemico_zona*) (malloc(sizeof(Nemico_zona)));
    strcpy(nemico_zona -> nome_nemico, "Democane");
      nemico_zona -> attacco_psichico = 5;
      nemico_zona -> difesa_psichica = 5;
      nemico_zona -> fortuna = 3;
      zona_ss -> tipo_nemico = 2;
  } else if (possibilita == 2 && counter_demotorzone == F){
  nemico_zona = (Nemico_zona*) (malloc(sizeof(Nemico_zona)));
    strcpy(nemico_zona -> nome_nemico, "Demotorzone");
      nemico_zona -> attacco_psichico = 10;
      nemico_zona -> difesa_psichica = 10;
      nemico_zona -> fortuna = 7;
      zona_ss -> tipo_nemico = 3;
    counter_demotorzone = T;
 } else if (possibilita == 2 && counter_demotorzone == T){
    nemico_zona = (Nemico_zona*) (malloc(sizeof(Nemico_zona)));
    strcpy(nemico_zona -> nome_nemico, "Democane");
      nemico_zona -> attacco_psichico = 5;
      nemico_zona -> difesa_psichica = 5;
      nemico_zona -> fortuna = 3;
      zona_ss -> tipo_nemico = 2;
 }
zona_ss -> presenza_nemico = T;
return nemico_zona;
}

static void passa(Giocatore* giocatore, boolean* turno_terminato){
printf("Il giocatore %s ha terminato il suo turno.\n", giocatore->nome_giocatore);
    *turno_terminato = T;
}

static void stampa_zona_attuale (Giocatore* giocatore){
if (giocatore -> mondo == 0){
  printf("INFO ZONA DEL MONDO REALE:\n");
printf("\tTipo: %s\n", verifica_tipo_zona(giocatore -> pos_mondoreale -> tipo));
printf("\tOggetto: %s\n", verifica_tipo_oggetto(giocatore -> pos_mondoreale));
printf("\tNemico: %s\n",  verifica_tipo_nemico_mr(giocatore -> pos_mondoreale));

} else {
  printf("INFO ZONA DEL SOPRASOTTO:\n");
printf("\tTipo: %s\n", verifica_tipo_zona(giocatore -> pos_soprasotto -> tipo));
printf("\tNemico: %s\n", verifica_tipo_nemico_ss(giocatore -> pos_soprasotto));
}
}

static void attacca(Giocatore* giocatore){
  time_t t;
srand((unsigned)time(&t));
Nemico_zona* nemico = NULL;
if (giocatore -> mondo == 0){
  nemico = giocatore -> pos_mondoreale -> nemico_zona;
} else {
  nemico = giocatore -> pos_soprasotto -> nemico_zona;
}
short att_gioc = 0, dif_gioc = 0, att_nem = 0, dif_nem = 0, fort_gioc = 0, fort_nem = 0, result_gioc = 0, result_nem = 0;
printf ("Inizia lo scontro tra %s e %s:\n", giocatore -> nome_giocatore, nemico -> nome_nemico);
att_gioc = (rand() % 10) + giocatore -> attacco_psichico;
dif_gioc = (rand() % 10) + giocatore -> difesa_psichica;
att_nem = (rand() % 10) + nemico -> attacco_psichico;
dif_nem = (rand() % 10) + nemico -> difesa_psichica;
fort_gioc = rand () % 21;
fort_nem = rand () % 21;
if (fort_gioc < (giocatore -> fortuna)){
  printf ("%s è stato baciato dalla fortuna le sue statistiche sono raddoppiate per questo combattimento!!!\n", giocatore -> nome_giocatore);
  att_gioc = att_gioc * 2;
  dif_gioc = dif_gioc * 2;
}
if (fort_nem < (nemico -> fortuna)){
  printf ("%s è molto arrabbiato le sue statistiche sono raddoppiate per questo combattimento!!!\n", nemico -> nome_nemico);
  att_nem = att_nem * 2;
  dif_nem = dif_nem * 2;
}
result_gioc = att_gioc - dif_nem;
result_nem = att_nem - dif_gioc;
if (result_gioc >= result_nem){
  printf ("%s ha vinto contro %s\n", giocatore -> nome_giocatore, nemico -> nome_nemico);
boolean sconf_nem;
sconf_nem = rand() % 2;
//Deallochiamo la memoria se il nemico viene sconfitto
if (sconf_nem == 1){
  printf ("Hai scacciato %s dalla zona\n", nemico -> nome_nemico);
  free(nemico);
nemico = NULL;
if (giocatore -> mondo == 0){
  giocatore -> pos_mondoreale -> nemico_zona = NULL;
  giocatore -> pos_mondoreale -> presenza_nemico = F;
  giocatore -> pos_mondoreale ->tipo_nemico = nessun_nemico;
} else {
  if (giocatore -> pos_soprasotto -> tipo_nemico == demotorzone){
  counter_demotorzone = F;
  printf ("Complimenti %s sconfiggendo il Demotorzone hai completato il gioco e raggiunto la vittoria!!\n", giocatore->nome_giocatore);
  registra_vincitore(giocatore);
}
  giocatore -> pos_soprasotto -> nemico_zona = NULL;
  giocatore -> pos_soprasotto -> presenza_nemico = F;
  giocatore -> pos_soprasotto -> tipo_nemico = nessun_nemico;
}
}
} else {
  printf ("%s è stato sconfitto da %s\n", giocatore -> nome_giocatore, nemico -> nome_nemico);
  for (int i = 0; i < num_giocatori; i++){
    if (giocatori[i] == giocatore){
      free(giocatori[i]);
      giocatori[i] = NULL;
    }
  }
  giocatori_morti++;
} 
nemico = NULL;
}

static void raccogli_oggetto (Giocatore* giocatore){
  if (giocatore -> pos_mondoreale -> oggetto == 0){
    printf ("Non ci sono oggetti in questa zona\n");
    return;
  } else {
    if (giocatore -> zaino[0] == 0){
      printf ("Hai messo %s nel primo spazio dello zaino\n", verifica_zaino(giocatore -> pos_mondoreale ->oggetto));
      giocatore -> zaino[0] = giocatore -> pos_mondoreale -> oggetto;
    } else if (giocatore -> zaino[1] == 0){
      printf ("Hai messo %s nel secondo spazio dello zaino\n", verifica_zaino(giocatore -> pos_mondoreale ->oggetto));
      giocatore -> zaino[1] = giocatore -> pos_mondoreale -> oggetto;      
    } else if (giocatore -> zaino[2] == 0){
      printf ("Hai messo %s nel terzo spazio dello zaino\n", verifica_zaino(giocatore -> pos_mondoreale ->oggetto));      
      giocatore -> zaino[2] = giocatore -> pos_mondoreale -> oggetto;
    } else {
      printf ("Il tuo zaino è pieno non puoi raccogliere l'oggetto\n");
    }
    giocatore -> pos_mondoreale -> oggetto = nessun_oggetto;
  } 
}

static char* verifica_zaino (enum Tipo_oggetto oggetto){
    switch (oggetto) {
    case 0: return "Nessun oggetto";
    case 1: return "Bicicletta";
    case 2: return "Maglietta fuocoinferno";
    case 3: return "Bussola";
    case 4: return "Schitarrata metallica";
  }
  return "";
}

static void utilizza_oggetto (Giocatore* giocatore){
  unsigned short scelta = 0;
  printf ("Zaino di %s\n", giocatore ->nome_giocatore);
for (int i = 0; i < 3; i++){
printf ("\t%d. %s\n", i+1, verifica_zaino(giocatore -> zaino[i]));
}
printf ("\t0. Chiudi lo zaino\n");
printf (">>");
scanf ("%hu", &scelta);
svuotabuffer();
if (scelta == 0 || scelta > 3 || giocatore -> zaino[scelta-1] == 0){
printf ("Scelta non valida!");
return;
}

enum Tipo_oggetto oggetto = giocatore -> zaino[scelta -1];
giocatore -> zaino[scelta-1] = 0;
attiva_oggetto(giocatore, oggetto);
}

static void attiva_oggetto(Giocatore* giocatore, enum Tipo_oggetto oggetto){
switch (oggetto)
{
case nessun_oggetto:
  printf ("Non ci sono oggetti in questo scompartimento dello zaino\n");
  break;
case bicicletta:
  printf ("Sali sulla tua bicicletta e sei molto più veloce! La tua difesa migliora di 4 punti!!\n");
  giocatore -> difesa_psichica +=  4;
  break;
case maglietta_fuocoinferno:
  printf ("Indossi la maglietta fuocoinferno e ti senti molto più sicuro! Il tuo attacco e difesa sono aumentati di 2!!\n");
  giocatore -> difesa_psichica +=  2; 
  giocatore -> attacco_psichico +=  2;
  break;
case bussola:
  printf ("Prendi in mano la tua bussola e riesci ad orientarti meglio! La tua fortuna aumenta di 3 punti!\n");
  giocatore -> fortuna += 3;
  break;
case schitarrata_metallica:
  printf ("Sei pronto ad utilizzare la chitarra per una bella schitarrata metallica!! Il tuo attacco migliora di 4 punti!\n");
  giocatore -> attacco_psichico += 4;
  break;
}
}

static void menu_combattimento(Giocatore* giocatore){
  unsigned short azione = 0;
  do{
    
      printf ("Quale azione vuoi eseguire in combattimento?\n");
      printf ("\t0. Attacca\n");
      printf ("\t1. Utilizza oggetto\n");
      printf ("\t2. Visualizza info nemico\n");
      printf (">>");
      scanf ("%hu", &azione);
      svuotabuffer();
    if (azione > 2){
      printf ("Comando non riconosciuto, riprova!\n");
    }  
    } while (azione > 2);

    switch (azione)
    {
    case 0:
      attacca(giocatore);
      break;
    case 1:
      utilizza_oggetto(giocatore);
      break;
    case 2:
      stampa_nemico(giocatore);
      break;
    }
}

static void stampa_nemico (Giocatore* giocatore){
Nemico_zona* nemico = NULL;
  if (giocatore -> mondo == 0){
nemico = giocatore -> pos_mondoreale -> nemico_zona;
  if (nemico == NULL){
    printf ("Non c'è nessun nemico da analizzare\n");
    return;
  } else 
printf ("INFO NEMICO:\n");
printf ("\tNome: %s\n", nemico -> nome_nemico);
printf ("\tAttacco: %hu\n", nemico -> attacco_psichico);
printf ("\tDifesa: %hu\n", nemico -> difesa_psichica);
printf ("\tFortuna: %hu\n", nemico -> fortuna);
 } else {
nemico = giocatore -> pos_soprasotto -> nemico_zona;
  if (nemico == NULL){
    printf ("Non c'è nessun nemico da analizzare\n");
    return;
  } else 
printf ("INFO NEMICO:\n");
printf ("\tNome: %s\n", nemico -> nome_nemico);
printf ("\tAttacco: %hu\n", nemico -> attacco_psichico);
printf ("\tDifesa: %hu\n", nemico -> difesa_psichica);
printf ("\tFortuna: %hu\n", nemico -> fortuna);
 }
 nemico = NULL;
}

static boolean verifica_presenza_nemico (Giocatore* giocatore) {
  if (giocatore -> mondo == 0){
    if (giocatore -> pos_mondoreale -> presenza_nemico) { 
      return T;
  } else {
  return F;
}
} else {
    if (giocatore -> pos_soprasotto -> presenza_nemico) { 
      return T;
  } else {
  return F;
}
}

}

static void registra_vincitore(Giocatore* giocatore) {
    for (int i = MAX_VINCITORI - 1; i > 0; i--) {
        vincitori_recenti[i] = vincitori_recenti[i - 1];
    }
    vincitori_recenti[0] = copia_nome(giocatore->nome_giocatore);
}

static char* copia_nome(const char* sorgente) {
    char* destinazione = (char*)malloc(strlen(sorgente) + 1);
    if (destinazione != NULL) {
        strcpy(destinazione, sorgente);
    }
    return destinazione;
}

void termina_gioco() {
  for (int i = 0; i < MAX_VINCITORI; i++){
    if (vincitori_recenti[i] != NULL){
      free(vincitori_recenti[i]);
      vincitori_recenti[i] = NULL;
    }
  }
  printf("Grazie per aver giocato!!\n");
}

void visualizza_crediti(){
printf("Crediti del Gioco\n");
    printf("Creatore: Jacopo Faedda\n");

    printf("Vincitori delle ultime tre partite:\n");
    for (int i = 0; i < MAX_VINCITORI; i++) {
        if (vincitori_recenti[i] != NULL) {
            printf("- %s\n", vincitori_recenti[i]);
        } else {
            printf("- [nessun vincitore registrato]\n");
        }
    }
    printf("\nGrazie per aver giocato!\n");
}

void svuotabuffer() {
    while ((c = getchar()) != '\n' && c != EOF);
}