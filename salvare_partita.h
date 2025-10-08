#ifndef salvare_partita_h
#define salvare_partita_h
#include "giocare_partita.h"
struct partita controllare_partita_vinta (struct partita partita_letta);
struct partita gestire_menu_salvataggi (struct partita partita_letta, const char nome_file_nuova_partita[]);
struct partita gestire_menu_carica_partita (const char nome_file_carica_partita[]);
struct partita aggiornare_salvataggi_file (struct partita partita_corrente);
void stampare_salvataggi (const char file_salvataggi[], const char file_stampa_salvataggi[]);
#endif
