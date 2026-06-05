#include <stdio.h>
#include "gamelib.h"
#include <stdlib.h>

extern void svuotabuffer();

void imposta_gioco();
void gioca();
void termina_gioco();
void visualizza_crediti();



int main(){
    int scelta = 0;
    do {
        printf ("\tBENVENUTO SU COSE STRANE!\n");
        printf ("Menu iniziale:\n");
        printf ("1)Imposta gioco\n");
        printf ("2)Gioca\n");
        printf ("3)Termina gioco\n");
        printf ("4)Visualizza crediti\n");
        printf (">>");
        scanf ("%d", &scelta);

        switch (scelta){
            case 1:
            imposta_gioco();
            break;

            case 2:
            gioca();
            break;

            case 3:
            termina_gioco();
            break;

            case 4:
            visualizza_crediti();
            break;

            default:
            printf ("Comando inserito non valido!\n");
        }
    } while (scelta != 3);
}
