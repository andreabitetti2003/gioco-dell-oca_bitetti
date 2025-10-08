#ifndef gestire_classifica_h
#define gestire_classifica_h
#include "giocare_partita.h"
#define LUNGHEZZA_NOME 6
#define NUMERO_CLASSIFICATI_MAX 10
#define NUMERO_CASSIFICATI 11
struct giocatore_classificato{
	char nome_giocatore[LUNGHEZZA_NOME];
	int numero_lanci;
};
struct classifica{
	struct giocatore_classificato elenco_giocatori[NUMERO_CASSIFICATI];
	int numero_giocatori;
};
//FUNZIONI FILE CLASSIFICA PROTOTIPI
void gestire_menu_classifica (const char nome_file_classifica[]);
void calcolare_classifica (struct partita partita_corrente);
void stampare_classifica (const char file_classifica[]);
#endif
