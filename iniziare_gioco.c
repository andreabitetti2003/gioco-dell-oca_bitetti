#include "giocare_partita.h"
#include "gestire_classifica.h"
#include "salvare_partita.h"
#include "gestire_aiuto.h"
#include "gestire_costanti.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include <unistd.h>
#define NUOVA_PARTITA 1
#define CARICA_PARTITA 2
#define AIUTO 3
#define CLASSIFICA 4
#define STATO_ABBANDONO 2
#define STATO_FINE_ESCI 3

//MENU PRINCIPALE
void gestire_menu_principale (const char nome_file_principale[]) ;
void controllare_menu_principale (int scelta_utente, const char nome_file_principale[]);
void stampare_inizio_fine_gioco (const char nome_file_inizio_fine[]);
int main(){
	setbuf (stdout, NULL);
	const char *FILE_INIZIO = "inizio_gioco.txt";
	const char *FILE_MENU_PRINCIPALE = "menu_principale.txt";
	stampare_inizio_fine_gioco (FILE_INIZIO);
	gestire_menu_principale (FILE_MENU_PRINCIPALE);
}
void gestire_menu_principale(const char nome_file_principale[]){
	int scelta_utente;
	stampare_intestazione_gioco (FILE_MESSAGGI);
	stampare_file (nome_file_principale);
	scelta_utente = controllare_scelta_intero (FINE_ESCI, CLASSIFICA);
	controllare_menu_principale (scelta_utente, nome_file_principale);
}
void controllare_menu_principale (int scelta_utente, const char nome_file_principale[]){
	const char *FILE_MENU_NUOVA_PARTITA = "menu_nuova_partita.txt";
	const char *FILE_MENU_CARICA_PARTITA = "menu_carica_partita.txt";
	const char *FILE_MENU_AIUTO = "menu_aiuto.txt";
	const char *FILE_MENU_CLASSIFICA = "menu_esci.txt";
	const char *FILE_FINE = "fine_gioco.txt";
	struct partita partita_letta;
	if (scelta_utente == NUOVA_PARTITA) {
		partita_letta = gestire_menu_nuova_partita (FILE_MENU_NUOVA_PARTITA);
		partita_letta = effettuare_operazioni_gioco (partita_letta);
		if (leggere_stato_partita (partita_letta) == STATO_FINE_ESCI) {
			gestire_menu_principale (nome_file_principale);
		} else {
			controllare_menu_principale (NUOVA_PARTITA, nome_file_principale);
		}
	} else if (scelta_utente == CARICA_PARTITA) {
		partita_letta = gestire_menu_carica_partita (FILE_MENU_CARICA_PARTITA);
		partita_letta = controllare_partita_vinta (partita_letta);
		if (leggere_stato_partita (partita_letta) == STATO_FINE_ESCI) {
			gestire_menu_principale (nome_file_principale);
		} else {
			controllare_menu_principale (CARICA_PARTITA, nome_file_principale);
		}

	} else if (scelta_utente == AIUTO) {
		gestire_menu_aiuto (FILE_MENU_AIUTO);
		gestire_menu_principale (nome_file_principale);
	} else if (scelta_utente == CLASSIFICA) {
		gestire_menu_classifica(FILE_MENU_CLASSIFICA);
		gestire_menu_principale (nome_file_principale);
	} else if (scelta_utente == FINE_ESCI) {
		stampare_inizio_fine_gioco (FILE_FINE);
	}
}
void stampare_inizio_fine_gioco (const char nome_file_inizio_fine[]) {
	#define TEMPO_ATTESA 5
	stampare_intestazione_gioco (FILE_MESSAGGI);
	stampare_file (nome_file_inizio_fine);
	sleep (TEMPO_ATTESA);
}
