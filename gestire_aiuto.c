#include "gestire_aiuto.h"
#include "giocare_partita.h"
#include "gestire_costanti.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define FINE_ESCI 0
#define REGOLE_GIOCO 1
#define MANUALE_GIOCO 2
//MENU AIUTO PROTOTIPI
void controllare_menu_aiuto (int scelta_utente, const char nome_file_aiuto[]);
void gestire_menu_regole (const char nome_file_regole[], const char nome_file_aiuto[]);
void gestire_menu_manuale (const char nome_file_manuale[], const char nome_file_aiuto[]);

//STAMPARE AIUTO PROTOTIPI
void stampare_aiuto (const char nome_file[]);

//MENU AIUTO FUNZIONI
void gestire_menu_aiuto (const char nome_file_aiuto[]) {
	int scelta_utente;
	stampare_intestazione_gioco (FILE_MESSAGGI);
	stampare_file (nome_file_aiuto);
	scelta_utente = controllare_scelta_intero (FINE_ESCI, MANUALE_GIOCO);
	controllare_menu_aiuto (scelta_utente, nome_file_aiuto);
}
void controllare_menu_aiuto (int scelta_utente, const char nome_file_aiuto[]) {
	const char *FILE_MENU_ESCI = "menu_esci.txt";
	if (scelta_utente == REGOLE_GIOCO) {
		gestire_menu_regole (FILE_MENU_ESCI, nome_file_aiuto);
	} else if (scelta_utente == MANUALE_GIOCO) {
		gestire_menu_manuale (FILE_MENU_ESCI, nome_file_aiuto);
	}
}
void gestire_menu_regole (const char nome_file_regole[], const char nome_file_aiuto[]) {
	const char *FILE_REGOLE = "regole.txt";
	stampare_intestazione_gioco (FILE_MESSAGGI);
	stampare_aiuto (FILE_REGOLE);
	stampare_file (nome_file_regole);
	verificare_esci (FINE_ESCI, FINE_ESCI);
	gestire_menu_aiuto (nome_file_aiuto);
}
void gestire_menu_manuale (const char nome_file_manuale[], const char nome_file_aiuto[]) {
	const char *FILE_MANUALE = "manuale.txt";
	stampare_intestazione_gioco (FILE_MESSAGGI);
	stampare_aiuto (FILE_MANUALE);
	stampare_file (nome_file_manuale);
	verificare_esci (FINE_ESCI, FINE_ESCI);
	gestire_menu_aiuto (nome_file_aiuto);
}

//STAMPARE AIUTO FUNZIONI
void stampare_aiuto (const char nome_file[]) {
	FILE *file_leggere;
	stampare_carattere (FINE_RIGA);
	if ((file_leggere = fopen (nome_file,"r")) == NULL) {
			printf ("Errore nell'apertura del file \n");
	} else {
		char carattere;
		while( (carattere = getc (file_leggere)) != EOF) {
			stampare_carattere (carattere);
		}
		fclose (file_leggere);
	}
}
