#include "giocare_partita.h"
#include "gestire_classifica.h"
#include "salvare_partita.h"
#include "gestire_costanti.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<windows.h>
#include<conio.h>
#define COLORE_GRASSETTO_BLU "\e[1;34m"
#define COLORE_SPENTO_BLU "\e[m"
#define COLORE_GRASSETTO_ROSSO "\e[1;31m"
#define COLORE_SPENTO_ROSSO "\e[m"
#define PARI 0
#define DISPARI 1
#define NUMERO_COLONNE 15
#define LUNGHEZZA_MAX 90
#define CASELLA_VUOTA 0
#define OCA 9
#define PONTE 6
#define LOCANDA 19
#define POZZO 31
#define LABIRINTO 42
#define PRIGIONE 52
#define SCHELETRO 58
#define COD_OCA 1
#define COD_PONTE 2
#define COD_LOCANDA 3
#define COD_POZZO 4
#define COD_LABIRINTO 5
#define COD_PRIGIONE 6
#define COD_SCHELETRO 7
#define COD_FINE 8
#define LANCIO_MINIMO_SINGOLO 1
#define LANCIO_MASSIMO_SINGOLO 6
#define PRIMO_DADO 0
#define SECONDO_DADO 1
#define LANCIA_DADI 1
#define SALVA_PARTITA 2
#define SALVA_PARTITA_VITTORIA 1
#define ABBANDONA_PARTITA 0
const char *TRATTINI = "-----";
const char TRATTINO = '-';
const char *SPAZI = "     ";
#define FINE_STRINGA '\0'
#define NUMERO_SPAZI_PERCORSO 2
#define NUMERO_GIOCATORI_MAX 4
#define INIZIO_PARTITA_PREDEFINITA 1
#define CONFIGURA_PARTITA 2
#define STATO_SALVA_PARTITA 1
#define STATO_ABBANDONA_PARTITA 2
#define STATO_FINE_ESCI 3
#define NUMERO_FINE_RIGA_INSERIMENTO_1 10
#define NUMERO_FINE_RIGA_INSERIMENTO_2 9
#define COD_ERRORE 28

//GESTIRE PARTITA PROTOTIPI
struct partita scrivere_giocatore (struct partita partita_corrente, struct giocatore giocatore_corrente, int posizione);
struct partita scrivere_numero_giocatori (struct partita partita_corrente, int numero_giocatori);
struct partita scrivere_turno_giocatore (struct partita partita_corrente, int turno_giocatore);
struct partita scrivere_percorso (struct partita partita_corrente, struct percorso percorso_oca);
struct partita scrivere_nome_partita (struct partita partita_corrente, char nome_partita[]);

//GESTIRE GIOCATORI PROTOTIPI
struct giocatore scrivere_carattere_pedina (struct giocatore giocatore_corrente, char carattere_pedina);
struct giocatore scrivere_stato (struct giocatore giocatore_corrente, int stato_corrente);
struct giocatore scrivere_numero_turni_blocco (struct giocatore giocatore_corrente, int numero_turni);
int leggere_dado_giocatore (struct giocatore giocatore_corrente, int posizione);
struct giocatore scrivere_dado_giocatore (struct giocatore giocatore_corrente, int dado, int posizione);

//GESTIRE PERCORSO PROTOTIPI

int leggere_casella (struct percorso percorso_oca, int pos);
struct percorso scrivere_casella (struct percorso percorso_oca, int pos, int casella);
struct percorso scrivere_dimensione (struct percorso percorso_oca, int nuova_dimensione);
struct percorso svuotare_percorso (struct percorso percorso_oca);
struct percorso calcolare_percorso (struct percorso percorso_oca);
struct percorso controllare_posizione_oca (struct percorso percorso_oca, int pos, int codice);
int calcolare_posizione (int primo_termine, int secondo_termine, int quarto_termine);
int calcolare_parte_intera (float decimale);
int calcolare_pari_dispari (int numero);
int calcolare_resto_divisione (int dividendo, int divisore);
void stampare_percorso (struct partita partita_corrente);
int calcolare_numero_fine_riga_percorso (int numero_righe);
void stampare_trattini_inizio_fine (struct percorso percorso_oca, int numero_casella, int numero_righe);
int definire_trattini_inizio_fine(struct percorso percorso_oca, int numero_casella, int numero_righe);
int definire_spazi_inizio_fine (struct percorso percorso_oca, int numero_casella, int numero_trattini, int numero_righe);
int calcolare_numero_trattini_ultima_riga (int numero_casella);
int calcolare_numero_spazi_ultima_riga (int numero_casella, int numero_righe);
int calcolare_numero_spazi_righe (int numero_righe);
int calcolare_numero_trattini_righe (int numero_righe);
void stampare_trattini_righe (int numero_trattini);
int gestire_caselle (struct partita partita_corrente, int numero_casella, int numero_righe);
int gestire_stampa_caselle_riga (struct partita partita_corrente, int numero_casella, int casella_stampare, int numero_righe);
int calcolare_stampa_sx_dx (struct percorso percorso_oca, int numero_casella, int numero_righe);
int calcolare_numero_spazi_celle_ultima_riga (struct percorso percorso_oca, int numero_casella, int numero_righe);
int definire_tipo_casella (struct partita partita_corrente, int casella_stampare);
int gestire_tipo_casella (struct partita partita_corrente, int casella_stampare, int tipo_casella, int numero_righe);
int aggiornare_casella_stampare (int casella_stampare, int numero_righe);
int controllare_numero_giocatori (struct partita partita_corrente, int casella_stampare);
void stampare_pedine_giocatori (struct partita partita_corrente, int casella_stampare);
void stampare_casella_speciale (int casella_stampare);
void stampare_casella (int casella_stampare);

//MENU PROTOTIPI
struct partita controllare_menu_nuova_partita (int scelta_utente);
struct partita iniziare_partita_predefinita (struct partita partita_letta, const char nome_file_inserimento[]);
struct partita configurare_partita (struct partita partita_letta, const char nome_file_inserimento[]);

//CONTROLLI INSERIMENTO DATI
void stampare_eventuale_errore (int risultato_controllo, int numero_colonne);
int calcolare_colonna_intero (int prima_scelta, int ultima_scelta);
void stampare_messaggio_scelta_intero (const char nome_file[], int prima_scelta, int ultima_scelta);
void stampare_messaggio_scelta_diversi_intero (const char nome_file[], int prima_scelta, int ultima_scelta);
void stampare_messaggio_scelta_uguali_intero (const char nome_file[]);
int controllare_validita_scelta_intero (int scelta_utente_intera, int prima_scelta, int ultima_scelta);
int calcolare_valore_intero (char scelta_utente_c[], int dimensione_stringa);
int calcolare_valore_posizione (int posizione);
void leggere_tastiera (char scelta_utente_c[]);

//INSERIRE DATI PROTOTIPI
void gestire_menu_inserimento_nome_partita (char stringa_caratteri[], int codice_stampa, const char nome_file_inserimento[]);
void gestire_menu_inserimento_nome_giocatore (char stringa_caratteri[], int codice_stampa, const char nome_file_inserimento[], int cod_giocatore);
struct partita controllare_menu_inserimento_stringa (struct partita partita_letta, char stringa_caratteri[]);
int gestire_menu_inserimento_intero (int codice_stampa, int prima_scelta, int ultima_scelta, const char nome_file_inserimento[]);
struct partita controllare_menu_inserimento_intero (struct partita partita_letta, int scelta_utente);
void stampare_grafica_inserimento (int codice_stampa);
void stampare_grafica_inserimento_nome_giocatore (int codice_stampa, int cod_giocatore);

struct partita inserire_dati_partita (struct partita partita_letta, const char nome_file_inserimento[]);
struct partita richiedere_nome_partita (struct partita partita_letta, const char nome_file_inserimento[]);
struct partita richiedere_dati_percorso (struct partita partita_letta, const char nome_file_inserimento[]);
struct partita richiedere_dimensione_percorso (struct partita partita_letta, const char nome_file_inserimento[]);
struct partita definire_percorso (struct partita partita_letta);
struct partita richiedere_numero_giocatori (struct partita partita_letta, const char nome_file_inserimento[]);

struct partita richiedere_dati_giocatori (struct partita partita_letta, const char nome_file_inserimento[]);
struct partita inserire_dati_giocatori_predefiniti (struct partita partita_letta);
struct partita richiedere_nomi_giocatore (struct partita partita_letta, const char nome_file_inserimento[]);
void inserire_stringa_caratteri (char stringa_caratteri[]);
int controllare_stringa (char stringa_caratteri[], int lunghezza_stringa);
struct giocatore definire_pedina_giocatore (struct giocatore giocatore_corrente, int pos);

struct partita azzerare_dadi_giocatori (struct partita partita_letta);
//INSERIRE DATI PROTOTIPI PREDEFINITA
struct partita inserire_dati_partita_predefinita (struct partita partita_letta, const char nome_file_inserimento[]);
struct partita richiedere_dati_percorso_predefinita (struct partita partita_letta);
struct partita richiedere_numero_giocatori_predefinita (struct partita partita_letta);

//LANCIO DADI PROTITIPO
int lanciare_dadi (int valore_minimo, int valore_massimo);

//CALCOLA TURNO PROTOTIPO
struct partita calcolare_primo_turno (struct partita partita_letta);
void stampare_grafica_primo_turno (struct partita partita_letta);
void stampare_grafica_primo_turno_fine (struct partita partita_letta);
void stampare_inizio_primo_turno (struct partita partita_letta);
struct partita gestire_menu_calcolare_primo_turno (struct partita partita_letta);
struct partita gestire_menu_calcolare_primo_turno_fine (struct partita partita_letta);
struct partita controllare_menu_calcolare_primo_turno (struct partita partita_letta, int scelta_utente);
struct partita controllare_menu_calcolare_primo_turno_fine (struct partita partita_letta, int scelta_utente);
struct partita gestire_scelta_lancio_dadi (struct partita partita_letta);
struct partita controllare_lanci (struct partita partita_letta);
struct partita trovare_massimo_turno (struct partita partita_letta);
void stampare_tabella_primo_turno (struct partita partita_letta, int cod_stampa);
void stampare_tabella_giocatori_primo_turno (struct partita partita_letta, int cod_stampa);
void stampare_turno_giocatore_primo_turno (struct giocatore giocatore_corrente, int turno_giocatore, int posizione, int cod_stampa);
void stampare_dadi_primo_turno (struct giocatore giocatore_corrente, int posizione);

//GIOCARE PARTITA PROTOTIPO
struct partita giocare_partita (struct partita partita_letta);
void stampare_grafica_partita (struct partita partita_letta);
struct partita controllare_menu_partita (struct partita partita_letta);
struct partita gestire_menu_partita (struct partita partita_letta, int scelta_utente);
struct partita aggiornare_turno (struct partita partita_letta);
int calcolare_turno_precedente (struct partita partita_letta);
struct partita controllare_superamento_novanta (struct partita partita_letta, int lancio_dadi);
struct partita controllare_uscita_prigione_pozzo (struct partita partita_letta, int lancio_dadi);
int controllare_primo_lancio (struct partita partita_letta);
int controllare_nove_primo_lancio (struct percorso percorso_oca, int lancio_1, int lancio_2);
struct partita gestire_turno (struct partita partita_letta);
struct partita gestire_stato_giocatore (struct partita partita_letta);
struct partita gestire_menu_salvataggi_vittoria (struct partita partita_letta, const char nome_file_vittoria[]);
struct partita controllare_menu_salvataggi_vittoria (struct partita partita_letta, int scelta_utente);
void stampare_grafica_partita_fine (struct partita partita_letta);
void stampare_vincitore (struct partita partita_letta);
struct giocatore calcolare_giocatore_vincitore (struct partita partita_letta);
void stampare_dati_giocatore (struct giocatore giocatore_corrente);

//CASELLE SPECIALI PROTOTIPI
struct partita gestire_blocco_casella_locanda (struct partita partita_letta);
struct partita gestire_blocco_casella_pozzo_prigione (struct partita partita_letta);
int controllare_presenza_giocatori (struct partita partita_letta);
struct giocatore gestire_caselle_speciali (struct partita partita_letta, int lancio_dadi);
int ricavare_casella_giocatore (struct partita partita_letta);
struct giocatore controllare_caselle_speciali (struct partita partita_letta, int casella_giocatore_corrente, int lancio_dadi);
struct giocatore gestire_casella_oca_ponte (struct partita partita_letta, int lancio_dadi);
struct giocatore gestire_casella_labirinto (struct partita partita_letta, int lancio_dadi);
struct giocatore gestire_casella_pozzo_prigione (struct giocatore giocatore_corrente);
struct giocatore gestire_casella_locanda (struct giocatore giocatore_corrente);
struct giocatore gestire_casella_scheletro (struct giocatore giocatore_corrente);

//STAMPARE LEGENDA PROTOTIPI
void stampare_legenda (struct partita partita_letta);
void stampare_fine_riga_legenda (int posizione);
void stampare_intestazione_legenda (const char file_stampa_legenda[]);
void stampare_contenuto_legenda (struct partita partita_letta, const char file_stampa_legenda[]);
void stampare_giocatore_legenda (struct partita partita_letta, int posizione, const char file_stampa_legenda[]);
void stampare_giocatore_pieno_legenda (struct partita partita_letta, int posizione);
void stampare_turno_giocatore_legenda (struct giocatore giocatore_corrente, int turno_giocatore, int posizione);
void stampare_nome_giocatore (struct giocatore giocatore_corrente);
void stampare_nome_giocatore_evidenziato (struct giocatore giocatore_corrente);
void stampare_pedina (struct giocatore giocatore_corrente);
void stampare_casella_giocatori_legenda (struct giocatore giocatore_corrente);
void stampare_dadi_legenda (struct giocatore giocatore_corrente, int turno_precedente, int posizione);
void stampare_dadi_precedenti (int primo_dado, int secondo_dado);
void stampare_dadi_precedenti_nulli (int numero_spazi);
void stampare_caselle_speciali_legenda (struct percorso percorso_oca, int posizione);
int calcolare_casella_speciale_legenda (struct percorso percorso_oca, int cod_casella_speciale);
void stampare_casella_speciale_legenda (int casella, int codice_messaggio);
void stampare_caselle_oca_legenda (int cod_stampa);
void  gotoxy (int x, int  y);

//funzione go_to_xy
void  gotoxy(int x, int  y) {
	COORD CursorPos = {x, y};
	HANDLE hConsole = GetStdHandle (STD_OUTPUT_HANDLE);
	SetConsoleCursorPosition (hConsole, CursorPos);
}

//LEGGERE DA FILE UNA RIGA FUNZIONI
void leggere_riga_file (char stringa_letta[], const char nome_file[], int posizione) {
	FILE *file_leggere;
	if ((file_leggere = fopen (nome_file,"r")) == NULL) {
			printf ("Errore nell'apertura del file \n");
	} else {
	char carattere;
	int i;
	i = 1;
	while (i < posizione) {
		while ((carattere = getc (file_leggere)) != FINE_RIGA) {
		}
		i++;
	}
	i=0;
	carattere = getc (file_leggere);
	while ((carattere != FINE_RIGA) && (carattere != EOF) && (i < DIMENSIONE_STRINGA_MESSAGGI)) {
		stringa_letta[i] = carattere;
		i++;
		carattere = getc (file_leggere);
	}
		stringa_letta[i] = FINE_STRINGA;
		fclose (file_leggere);
	}
}
//MENU PARITA FUNZIONI
struct partita gestire_menu_nuova_partita (const char nome_file_nuova_partita[]) {
	int scelta_utente;
	struct partita partita_letta;
	stampare_intestazione_gioco (FILE_MESSAGGI);
	stampare_file (nome_file_nuova_partita);
	scelta_utente = controllare_scelta_intero (FINE_ESCI, CONFIGURA_PARTITA);
	partita_letta = controllare_menu_nuova_partita (scelta_utente);
	return partita_letta;
}
struct partita controllare_menu_nuova_partita (int scelta_utente) {
	struct partita partita_letta;
	const char *FILE_MENU_INSERIMENTO = "menu_esci.txt";
	if(scelta_utente == INIZIO_PARTITA_PREDEFINITA) {
		partita_letta = iniziare_partita_predefinita (partita_letta, FILE_MENU_INSERIMENTO);
	} else if (scelta_utente == CONFIGURA_PARTITA) {
		partita_letta = configurare_partita (partita_letta, FILE_MENU_INSERIMENTO);
	} else if (scelta_utente == FINE_ESCI) {
		partita_letta = scrivere_stato_partita (partita_letta, STATO_FINE_ESCI);
	}
	return partita_letta;
}
struct partita iniziare_partita_predefinita (struct partita partita_letta, const char nome_file_inserimento[]) {
	partita_letta = inserire_dati_partita_predefinita (partita_letta, nome_file_inserimento);
	partita_letta = calcolare_primo_turno (partita_letta);
	return partita_letta;
}
struct partita configurare_partita (struct partita partita_letta, const char nome_file_inserimento[]) {
	partita_letta = inserire_dati_partita (partita_letta, nome_file_inserimento);
	partita_letta = calcolare_primo_turno (partita_letta);
	return partita_letta;
}
struct partita effettuare_operazioni_gioco (struct partita partita_letta) {
	const char *FILE_MENU_SALVATAGGI = "menu_salvataggi.txt";
	partita_letta = giocare_partita (partita_letta);
	calcolare_classifica (partita_letta);
	partita_letta = aggiornare_salvataggi_file (partita_letta);
	partita_letta = gestire_menu_salvataggi (partita_letta, FILE_MENU_SALVATAGGI);
	return partita_letta;
}
struct partita effettuare_operazioni_gioco_finito (struct partita partita_letta) {
	partita_letta = giocare_partita (partita_letta);
	partita_letta = aggiornare_salvataggi_file (partita_letta);
	return partita_letta;
}
//FUNZIONE STAMPA NOME GIOCO
void stampare_intestazione_gioco (const char nome_file[]) {
	#define NOME_GIOCO 19
	#define RIGA_SEPARA_GIOCO 20
	system("CLS");
	stampare_messaggio_evidenziato (nome_file, NOME_GIOCO);
	stampare_carattere (FINE_RIGA);
	stampare_messaggio (nome_file, RIGA_SEPARA_GIOCO);
}

//CONTROLLI INSERIMENTO DATI
int controllare_scelta_intero (int prima_scelta, int ultima_scelta) {
	#define CONTROLLO_CORRETTO 0
	#define CONTROLLO_ERRATO 1
    int risultato_controllo, scelta_utente_intera, dimensione_stringa, numero_colonne;
    char scelta_utente_c[DIMENSIONE_STRINGA_MESSAGGI];
    stampare_messaggio_scelta_intero (FILE_MESSAGGI, prima_scelta,ultima_scelta);
    numero_colonne = calcolare_colonna_intero (prima_scelta, ultima_scelta);
    do {
    	leggere_tastiera (scelta_utente_c);
		dimensione_stringa = leggere_dimensione_stringa (scelta_utente_c);
		scelta_utente_intera = calcolare_valore_intero (scelta_utente_c, dimensione_stringa);
		risultato_controllo = controllare_validita_scelta_intero (scelta_utente_intera, prima_scelta, ultima_scelta);
		stampare_eventuale_errore (risultato_controllo, numero_colonne);
	} while ( risultato_controllo == CONTROLLO_ERRATO);
    return scelta_utente_intera;
}
void verificare_esci (int prima_scelta, int ultima_scelta) {
	#define CONTROLLO_CORRETTO 0
	#define CONTROLLO_ERRATO 1
    int risultato_controllo, scelta_utente_intera, dimensione_stringa, numero_colonne;
    char scelta_utente_c[DIMENSIONE_STRINGA_MESSAGGI];
    stampare_messaggio_scelta_intero (FILE_MESSAGGI, prima_scelta, ultima_scelta);
    numero_colonne = calcolare_colonna_intero (prima_scelta, ultima_scelta);
    do {
    	leggere_tastiera(scelta_utente_c);
		dimensione_stringa = leggere_dimensione_stringa (scelta_utente_c);
		scelta_utente_intera = calcolare_valore_intero (scelta_utente_c, dimensione_stringa);
		risultato_controllo = controllare_validita_scelta_intero (scelta_utente_intera, prima_scelta, ultima_scelta);
		stampare_eventuale_errore (risultato_controllo, numero_colonne);
	} while (risultato_controllo == CONTROLLO_ERRATO);
}
void stampare_eventuale_errore (int risultato_controllo, int numero_colonne) {
	#define RIGA_XY 23
	if (risultato_controllo == CONTROLLO_ERRATO) {
		stampare_messaggio (FILE_MESSAGGI, COD_ERRORE);
		gotoxy (numero_colonne, RIGA_XY);
	}
}
int calcolare_colonna_intero (int prima_scelta, int ultima_scelta) {
	#define COLONNE_1 30
	#define COLONNE_2 19
	#define COLONNE_3 37
	int numero_colonne, numero_cifre_1, numero_cifre_2;
	if (prima_scelta != ultima_scelta) {
		if (prima_scelta == FINE_ESCI) {
			numero_colonne = COLONNE_1;
		} else {
			numero_cifre_1 = calcolare_numero_cifre (prima_scelta);
			numero_cifre_2 = calcolare_numero_cifre (ultima_scelta);
			numero_colonne = COLONNE_3 + numero_cifre_1 + numero_cifre_2;
		}
	} else {
		numero_colonne = COLONNE_2;
	}
	return numero_colonne;
}
void stampare_messaggio_scelta_intero (const char nome_file[], int prima_scelta, int ultima_scelta) {
	if (prima_scelta != ultima_scelta) {
		stampare_messaggio_scelta_diversi_intero (nome_file, prima_scelta, ultima_scelta);
	} else {
		stampare_messaggio_scelta_uguali_intero (nome_file);
	}
}
void stampare_messaggio_scelta_diversi_intero (const char nome_file[], int prima_scelta, int ultima_scelta) {
	#define COD_OPZIONE_INTERO1 23
	#define COD_OPZIONE_INTERO2 24
	#define COD_OPZIONE_INTERO3 25
	#define COD_OPZIONE_INTERO4 26
	stampare_carattere (FINE_RIGA);
	stampare_messaggio (nome_file, COD_OPZIONE_INTERO1);
	stampare_intero (prima_scelta);
	stampare_messaggio (nome_file, COD_OPZIONE_INTERO2);
	stampare_intero (ultima_scelta);
	if (prima_scelta != FINE_ESCI) {
		stampare_messaggio (nome_file, COD_OPZIONE_INTERO3);
	}
	stampare_messaggio (nome_file, COD_OPZIONE_INTERO4);
}
void stampare_messaggio_scelta_uguali_intero (const char nome_file[]) {
	#define COD_OPZIONE_INTERO5 27
	stampare_carattere (FINE_RIGA);
	stampare_messaggio (nome_file, COD_OPZIONE_INTERO5);
}

int controllare_validita_scelta_intero (int scelta_utente_intera, int prima_scelta, int ultima_scelta) {
	int risultato_controllo_valore;
	risultato_controllo_valore = CONTROLLO_ERRATO;
	if (((scelta_utente_intera >= prima_scelta) && (scelta_utente_intera <= ultima_scelta)) || (scelta_utente_intera == FINE_ESCI)) {
		risultato_controllo_valore = CONTROLLO_CORRETTO;
	} else {
		risultato_controllo_valore = CONTROLLO_ERRATO;
	}
	return risultato_controllo_valore;
}
int calcolare_valore_intero (char scelta_utente_c[], int dimensione_stringa) {
	#define COD_ASCII 48
	int i, j, valore_intero, valore_singolo;
	i = 0;
	j = dimensione_stringa;
	valore_intero = 0;
	while (i < dimensione_stringa) {
		valore_singolo = scelta_utente_c[i] - COD_ASCII;
		valore_intero = valore_intero + (valore_singolo * calcolare_valore_posizione (j));
		j--;
		i++;
	}
	return valore_intero;
}
int calcolare_valore_posizione (int posizione) {
	#define BASE_POTENZA 10
	#define POSIZIONE_MINIMA 1
	int i, risultato;
	i = 1;
	risultato = POSIZIONE_MINIMA;
	if (posizione > POSIZIONE_MINIMA) {
		while (i < posizione) {
			risultato = risultato * BASE_POTENZA;
			i++;
		}
	}
	return risultato;
}
void leggere_tastiera (char scelta_utente_c[]) {
	scanf ("%s", scelta_utente_c);
}
void inserire_stringa_caratteri (char stringa_caratteri[]) {
	#define COD_OPZIONE_CARATTERI 22
	#define NUMERO_COLONNA_CARATTERI 49
	int lunghezza_stringa, risultato_controllo;
	risultato_controllo = CONTROLLO_ERRATO;
	stampare_carattere (FINE_RIGA);
	stampare_messaggio (FILE_MESSAGGI, COD_OPZIONE_CARATTERI);
	do {
		leggere_tastiera (stringa_caratteri);
		lunghezza_stringa = leggere_dimensione_stringa (stringa_caratteri);
		risultato_controllo = controllare_stringa (stringa_caratteri, lunghezza_stringa);
		stampare_eventuale_errore (risultato_controllo, NUMERO_COLONNA_CARATTERI);
	} while (risultato_controllo == CONTROLLO_ERRATO);
}
int controllare_stringa (char stringa_caratteri[], int lunghezza_stringa) {
	#define CAR_MIN_MINUSC 'a'
	#define CAR_MAX_MINUSC 'z'
	#define CAR_MIN_MAIUSC 'A'
	#define CAR_MAX_MAIUSC 'Z'
	#define CAR_SPAZIO ' '
	#define LUNGHEZZA_STRINGA_MAX 5
	#define LUNGHEZZA_STRINGA_MIN 1
	#define CONTROLLO_CORRETTO 0
	#define CONTROLLO_ERRATO 1
	#define ESCI_FINE_CARATTERE 48
    int risultato_controllo;
    int i;
    i = 0;
    if ((lunghezza_stringa == LUNGHEZZA_STRINGA_MIN) && (stringa_caratteri[i] == ESCI_FINE_CARATTERE)) {
    	risultato_controllo = CONTROLLO_CORRETTO;
	} else if (lunghezza_stringa <= LUNGHEZZA_STRINGA_MAX) {
        risultato_controllo = CONTROLLO_CORRETTO;
        while ((i < lunghezza_stringa) && (risultato_controllo == CONTROLLO_CORRETTO)) {
			if (((stringa_caratteri[i] >= CAR_MIN_MINUSC && stringa_caratteri[i] <= CAR_MAX_MINUSC) ||
			(stringa_caratteri[i] >= CAR_MIN_MAIUSC && stringa_caratteri[i] <= CAR_MAX_MAIUSC)) &&
					(stringa_caratteri[i] != CAR_SPAZIO)){
				risultato_controllo = CONTROLLO_CORRETTO;
			} else {
				risultato_controllo = CONTROLLO_ERRATO;
			}
			i = i + 1;
        }
    } else {
    	risultato_controllo = CONTROLLO_ERRATO;
    }
    return risultato_controllo;
}

//STAMPA DATI FUNZIONI
void stampare_stringa_caratteri (const char stringa_caratteri[]) {
	printf ("%s", stringa_caratteri);
}
void stampare_stringa_caratteri_blu (const char stringa_caratteri[]) {
	printf (COLORE_GRASSETTO_BLU"%s"COLORE_SPENTO_BLU, stringa_caratteri);
}
void stampare_carattere (const char carattere) {
	printf ("%c", carattere);
}
void stampare_carattere_rosso (const char carattere) {
	printf (COLORE_GRASSETTO_ROSSO"%c"COLORE_SPENTO_ROSSO, carattere);
}
void stampare_intero (int intero) {
	printf ("%d", intero);
}

//INSERIRE DATI FUNZIONI
void gestire_menu_inserimento_nome_partita (char stringa_caratteri[], int codice_stampa, const char nome_file_inserimento[]) {
	stampare_grafica_inserimento (codice_stampa);
	stampare_file (nome_file_inserimento);
	inserire_stringa_caratteri (stringa_caratteri);
}
struct partita controllare_menu_inserimento_stringa (struct partita partita_letta,char stringa_caratteri[]) {
	#define PRIMA_POSIZIONE 0
	if(stringa_caratteri[PRIMA_POSIZIONE] == ESCI_FINE_CARATTERE) {
		partita_letta = scrivere_stato_partita (partita_letta, STATO_ABBANDONA_PARTITA);
	}
	return partita_letta;
}
void gestire_menu_inserimento_nome_giocatore (char stringa_caratteri[], int codice_stampa, const char nome_file_inserimento[], int cod_giocatore) {
	stampare_grafica_inserimento_nome_giocatore (codice_stampa, cod_giocatore);
	stampare_file (nome_file_inserimento);
	inserire_stringa_caratteri (stringa_caratteri);
}
int gestire_menu_inserimento_intero (int codice_stampa, int prima_scelta, int ultima_scelta, const char nome_file_inserimento[]) {
	int scelta_utente;
	stampare_grafica_inserimento (codice_stampa);
	stampare_file (nome_file_inserimento);
	scelta_utente = controllare_scelta_intero (prima_scelta, ultima_scelta);
	return scelta_utente;
}
struct partita controllare_menu_inserimento_intero (struct partita partita_letta,int scelta_utente) {
	#define PRIMA_POSIZIONE 0
	if (scelta_utente == FINE_ESCI) {
		partita_letta = scrivere_stato_partita (partita_letta, STATO_ABBANDONA_PARTITA);
	}
	return partita_letta;
}
void stampare_grafica_inserimento (int codice_stampa) {
	stampare_intestazione_gioco (FILE_MESSAGGI);
	stampare_fine_riga (NUMERO_FINE_RIGA_INSERIMENTO_1);
	stampare_messaggio (FILE_MESSAGGI, codice_stampa);
	stampare_fine_riga (NUMERO_FINE_RIGA_INSERIMENTO_2);
}
void stampare_grafica_inserimento_nome_giocatore (int codice_stampa, int cod_giocatore) {
	stampare_intestazione_gioco (FILE_MESSAGGI);
	stampare_fine_riga (NUMERO_FINE_RIGA_INSERIMENTO_1);
	stampare_messaggio (FILE_MESSAGGI, codice_stampa);
	stampare_intero (cod_giocatore);
	stampare_fine_riga (NUMERO_FINE_RIGA_INSERIMENTO_2);
}
struct partita inserire_dati_partita (struct partita partita_letta, const char nome_file_inserimento[]) {
	#define VALORE_NULLO 0
	#define PRIMO_GIOCATORE 1
	partita_letta = scrivere_stato_partita (partita_letta, VALORE_NULLO);
	partita_letta = scrivere_codice_partita (partita_letta, VALORE_NULLO);
	partita_letta = scrivere_turno_giocatore (partita_letta, PRIMO_GIOCATORE);
	partita_letta = richiedere_nome_partita (partita_letta, nome_file_inserimento);
	partita_letta = richiedere_dati_percorso (partita_letta, nome_file_inserimento);
	partita_letta = richiedere_numero_giocatori (partita_letta, nome_file_inserimento);
	partita_letta = richiedere_dati_giocatori (partita_letta, nome_file_inserimento);
	return partita_letta;
}
struct partita richiedere_nome_partita (struct partita partita_letta, const char nome_file_inserimento[]) {
	#define COD_RICHIESTA9 9
	char nome_partita[6];
	gestire_menu_inserimento_nome_partita (nome_partita, COD_RICHIESTA9, nome_file_inserimento);
	partita_letta = controllare_menu_inserimento_stringa (partita_letta, nome_partita);
	partita_letta = scrivere_nome_partita (partita_letta, nome_partita);
	return partita_letta;
}
struct partita richiedere_dati_percorso (struct partita partita_letta, const char nome_file_inserimento[]) {
	partita_letta = richiedere_dimensione_percorso (partita_letta, nome_file_inserimento);
	partita_letta = definire_percorso (partita_letta);
	return partita_letta;
}
struct partita richiedere_dimensione_percorso (struct partita partita_letta, const char nome_file_inserimento[]) {
	#define NUMERO_MIN_DIMENSIONE 50
	#define NUMERO_MAX_DIMENSIONE 90
	#define COD_RICHIESTA 10
	int dimensione_percorso;
	struct percorso percorso_oca;
	if (leggere_stato_partita (partita_letta) != STATO_ABBANDONA_PARTITA) {
		dimensione_percorso = gestire_menu_inserimento_intero (COD_RICHIESTA, NUMERO_MIN_DIMENSIONE, NUMERO_MAX_DIMENSIONE, nome_file_inserimento);
		percorso_oca = scrivere_dimensione (percorso_oca, dimensione_percorso);
		partita_letta = controllare_menu_inserimento_intero (partita_letta, dimensione_percorso);
		partita_letta = scrivere_percorso (partita_letta, percorso_oca);
	}
	return partita_letta;
}
struct partita definire_percorso (struct partita partita_letta) {
	struct percorso percorso_oca;
	if (leggere_stato_partita(partita_letta) != STATO_ABBANDONA_PARTITA) {
		percorso_oca = leggere_percorso (partita_letta);
		percorso_oca = svuotare_percorso (percorso_oca);
		percorso_oca = calcolare_percorso (percorso_oca);
		partita_letta = scrivere_percorso (partita_letta, percorso_oca);
	}
	return partita_letta;
}
struct partita richiedere_numero_giocatori (struct partita partita_letta, const char nome_file_inserimento[]) {
    #define NUMERO_MIN_GIOCATORI 2
	#define NUMERO_MAX_GIOCATORI 4
	int numero_giocatori;
	#define COD_RICHIESTA11 11
	if (leggere_stato_partita(partita_letta) != STATO_ABBANDONA_PARTITA) {
		numero_giocatori = gestire_menu_inserimento_intero (COD_RICHIESTA11, NUMERO_MIN_GIOCATORI, NUMERO_MAX_GIOCATORI, nome_file_inserimento);
		partita_letta =  scrivere_numero_giocatori (partita_letta, numero_giocatori);
		partita_letta = controllare_menu_inserimento_intero (partita_letta, numero_giocatori);
	}
	return partita_letta;
}
struct partita richiedere_dati_giocatori (struct partita partita_letta, const char nome_file_inserimento[]) {
	#define VALORE_NULLO 0
	if (leggere_stato_partita(partita_letta) != STATO_ABBANDONA_PARTITA) {
		partita_letta = inserire_dati_giocatori_predefiniti (partita_letta);
		partita_letta = richiedere_nomi_giocatore (partita_letta, nome_file_inserimento);
	}
	return partita_letta;
}
struct partita inserire_dati_giocatori_predefiniti (struct partita partita_letta) {
	int i;
	i = 1;
	struct giocatore giocatore_corrente;
	if (leggere_stato_partita (partita_letta) != STATO_ABBANDONA_PARTITA) {
		while (i <= leggere_numero_giocatori (partita_letta)) {
			giocatore_corrente = definire_pedina_giocatore (giocatore_corrente, i);
			giocatore_corrente = scrivere_posizione_casella (giocatore_corrente, VALORE_NULLO);
			giocatore_corrente = scrivere_numero_lanci_dadi (giocatore_corrente, VALORE_NULLO);
			giocatore_corrente = scrivere_stato (giocatore_corrente, VALORE_NULLO);
			giocatore_corrente = scrivere_numero_turni_blocco (giocatore_corrente, VALORE_NULLO);
			giocatore_corrente = scrivere_dado_giocatore (giocatore_corrente, VALORE_NULLO, PRIMO_DADO);
			giocatore_corrente = scrivere_dado_giocatore (giocatore_corrente, VALORE_NULLO, SECONDO_DADO);
			partita_letta = scrivere_giocatore (partita_letta, giocatore_corrente, i);
			i++;
		}
	}
	return partita_letta;
}
struct partita richiedere_nomi_giocatore (struct partita partita_letta, const char nome_file_inserimento[]) {
	#define COD_RICHIESTA12 12
	char nome_giocatore[6];
	struct giocatore giocatore_corrente;
	int i;
	i = 1;
	while ((i <= leggere_numero_giocatori (partita_letta)) && (leggere_stato_partita (partita_letta) != STATO_ABBANDONA_PARTITA)) {
		gestire_menu_inserimento_nome_giocatore (nome_giocatore, COD_RICHIESTA12, nome_file_inserimento, i);
		partita_letta = controllare_menu_inserimento_stringa (partita_letta, nome_giocatore);
		giocatore_corrente = leggere_giocatore (partita_letta, i);
		giocatore_corrente = scrivere_nome_giocatore (giocatore_corrente, nome_giocatore);
		partita_letta = scrivere_giocatore (partita_letta, giocatore_corrente, i);
		i++;
	}
	return partita_letta;
}
struct giocatore definire_pedina_giocatore (struct giocatore giocatore_corrente, int pos) {
	#define PEDINA_1 15
	#define PEDINA_2 16
	#define PEDINA_3 17
	#define PEDINA_4 18
	#define POS_PEDINA 0
	char pedina[DIMENSIONE_STRINGA_MESSAGGI];
	if (pos == 1) {
		leggere_riga_file (pedina, FILE_MESSAGGI, PEDINA_1);
	} else if (pos == 2) {
		leggere_riga_file (pedina, FILE_MESSAGGI, PEDINA_2);
	} else if (pos == 3) {
 		leggere_riga_file (pedina, FILE_MESSAGGI, PEDINA_3);
	} else if (pos == 4) {
		leggere_riga_file (pedina, FILE_MESSAGGI, PEDINA_4);
	}
	giocatore_corrente = scrivere_carattere_pedina (giocatore_corrente, pedina[POS_PEDINA]);
	return giocatore_corrente;
}

//INSERIRE DATI FUNZIONI PREDEFINITA
struct partita inserire_dati_partita_predefinita (struct partita partita_letta, const char nome_file_inserimento[]) {
	partita_letta = scrivere_stato_partita (partita_letta, VALORE_NULLO);
	partita_letta = scrivere_codice_partita (partita_letta, VALORE_NULLO);
	partita_letta = scrivere_turno_giocatore (partita_letta, PRIMO_GIOCATORE);
	partita_letta = richiedere_nome_partita (partita_letta, nome_file_inserimento);
	partita_letta = richiedere_dati_percorso_predefinita (partita_letta);
	partita_letta = richiedere_numero_giocatori_predefinita (partita_letta);
	partita_letta = richiedere_dati_giocatori (partita_letta, nome_file_inserimento);
	return partita_letta;
}
struct partita richiedere_dati_percorso_predefinita (struct partita partita_letta) {
	struct percorso percorso_oca;
	percorso_oca = scrivere_dimensione (percorso_oca, LUNGHEZZA_MAX);
	percorso_oca = svuotare_percorso (percorso_oca);
	percorso_oca = calcolare_percorso (percorso_oca);
	partita_letta = scrivere_percorso (partita_letta, percorso_oca);
	return partita_letta;
}
struct partita richiedere_numero_giocatori_predefinita (struct partita partita_letta) {
	#define NUMERO_MIN_GIOCATORI 2
	partita_letta =  scrivere_numero_giocatori (partita_letta, NUMERO_MIN_GIOCATORI);
	return partita_letta;
}

//LANCIO DADI FUNZIONE
int lanciare_dadi (int valore_minimo, int valore_massimo) {
	int lancio;
	lancio = rand() % (valore_massimo) + valore_minimo;
	return lancio;
}

//CALCOLA TURNO FUNZIONE
struct partita gestire_menu_calcolare_primo_turno (struct partita partita_letta) {
	int scelta_utente;
	#define COD_PRIMA_RIGA 1
	const char *FILE_PRIMO_TURNO = "menu_calcolare_primo_turno.txt";
	stampare_file (FILE_PRIMO_TURNO);
	scelta_utente = controllare_scelta_intero (ABBANDONA_PARTITA, LANCIA_DADI);
	partita_letta = controllare_menu_calcolare_primo_turno (partita_letta, scelta_utente);
	return partita_letta;
}
struct partita gestire_menu_calcolare_primo_turno_fine (struct partita partita_letta) {
	int scelta_utente;
	#define CONTINUA_PARITA	1
	const char *FILE_PRIMO_TURNO_FINE = "menu_calcolare_primo_turno_2.txt";
	stampare_file (FILE_PRIMO_TURNO_FINE);
	scelta_utente = controllare_scelta_intero (ABBANDONA_PARTITA, CONTINUA_PARITA);
	partita_letta = controllare_menu_calcolare_primo_turno_fine (partita_letta, scelta_utente);
	return partita_letta;
}
struct partita controllare_menu_calcolare_primo_turno (struct partita partita_letta, int scelta_utente) {
	#define STATO_ABBANDONA_PARTITA 2
	if (scelta_utente ==  ABBANDONA_PARTITA) {
		partita_letta = scrivere_stato_partita (partita_letta, STATO_ABBANDONA_PARTITA);
	} else if (scelta_utente ==  CONTINUA_PARITA) {
		partita_letta = gestire_scelta_lancio_dadi (partita_letta);
	}
	return partita_letta;
}
struct partita controllare_menu_calcolare_primo_turno_fine (struct partita partita_letta, int scelta_utente) {
	#define STATO_ABBANDONA_PARTITA 2
	if (scelta_utente ==  ABBANDONA_PARTITA) {
		partita_letta = scrivere_stato_partita (partita_letta, STATO_ABBANDONA_PARTITA);
	}
	return partita_letta;
}
struct partita calcolare_primo_turno (struct partita partita_letta) {
	#define PARTITA 0
	if(leggere_stato_partita (partita_letta) == PARTITA) {
		while ((leggere_turno_giocatore (partita_letta) <= leggere_numero_giocatori (partita_letta)) && (leggere_stato_partita (partita_letta) == PARTITA)) {
			stampare_grafica_primo_turno (partita_letta);
			partita_letta = gestire_menu_calcolare_primo_turno (partita_letta);
			partita_letta = controllare_lanci (partita_letta);
		}
		if (leggere_stato_partita (partita_letta) == PARTITA) {
			partita_letta = trovare_massimo_turno (partita_letta);
			stampare_grafica_primo_turno_fine (partita_letta);
			partita_letta = gestire_menu_calcolare_primo_turno_fine (partita_letta);
			partita_letta = azzerare_dadi_giocatori (partita_letta);
		}
	}
	return partita_letta;
}
void stampare_grafica_primo_turno (struct partita partita_letta) {
	#define COD_MESSAGGIO 13
	#define NUMERO_RIGHE_PRIMO_TURNO 9
	#define COD_PRIMO_TURNO 0
	int numero_fine_riga;
	stampare_intestazione_gioco (FILE_MESSAGGI);
	stampare_carattere (FINE_RIGA);
	stampare_messaggio (FILE_MESSAGGI, COD_MESSAGGIO);
	stampare_carattere (FINE_RIGA);
	stampare_tabella_primo_turno (partita_letta, COD_PRIMO_TURNO);
	numero_fine_riga = NUMERO_RIGHE_PRIMO_TURNO - leggere_numero_giocatori (partita_letta);
	stampare_fine_riga (numero_fine_riga);
}
void stampare_grafica_primo_turno_fine (struct partita partita_letta) {
	#define NUMERO_RIGHE_PRIMO_TURNO_FINE 8
	#define COD_PRIMO_TURNO_FINE 1
	int numero_fine_riga;
	stampare_intestazione_gioco (FILE_MESSAGGI);
	stampare_carattere (FINE_RIGA);
	stampare_messaggio (FILE_MESSAGGI, COD_MESSAGGIO);
	stampare_carattere (FINE_RIGA);
	stampare_tabella_primo_turno (partita_letta, COD_PRIMO_TURNO_FINE);
	stampare_inizio_primo_turno (partita_letta);
	numero_fine_riga = NUMERO_RIGHE_PRIMO_TURNO_FINE - leggere_numero_giocatori (partita_letta);
	stampare_fine_riga (numero_fine_riga);
}
void stampare_tabella_primo_turno (struct partita partita_letta, int cod_stampa) {
	#define PRIMA_RIGA_TABELLA 5
	const char *FILE_STAMPARE_TABELLA_PRIMO_TURNO = "file_stampare_tabella_primo_turno.txt";
	stampare_intestazione_tabella (FILE_STAMPARE_TABELLA_PRIMO_TURNO);
	stampare_tabella_giocatori_primo_turno (partita_letta, cod_stampa);
	stampare_struttura_tabella (FILE_STAMPARE_TABELLA_PRIMO_TURNO, PRIMA_RIGA_TABELLA);
}
void stampare_tabella_giocatori_primo_turno (struct partita partita_letta, int cod_stampa) {
	struct giocatore giocatore_corrente;
	#define NUMERO_SPAZI_TABELLA_P_TURNO 30
	int i, turno_giocatore;
	i = 1;
	stampare_carattere (FINE_RIGA);
	turno_giocatore = leggere_turno_giocatore (partita_letta);
	while (i <= leggere_numero_giocatori (partita_letta)) {
		giocatore_corrente = leggere_giocatore (partita_letta, i);
		stampare_spazi(NUMERO_SPAZI_TABELLA_P_TURNO, SPAZIO);
		stampare_turno_giocatore_primo_turno (giocatore_corrente, turno_giocatore, i, cod_stampa);
		stampare_pedina (giocatore_corrente);
		stampare_dadi_primo_turno (giocatore_corrente, i);
		stampare_carattere (FINE_RIGA);
		i++;
	}
}
void stampare_turno_giocatore_primo_turno (struct giocatore giocatore_corrente, int turno_giocatore, int posizione, int cod_stampa) {
	stampare_carattere (TRATTINO_VERTICALE);
	if((turno_giocatore == posizione) && (cod_stampa != COD_PRIMO_TURNO_FINE)) {
		stampare_nome_giocatore_evidenziato (giocatore_corrente);
	} else {
		stampare_nome_giocatore (giocatore_corrente);
	}
}
void stampare_dadi_primo_turno (struct giocatore giocatore_corrente, int posizione) {
	#define NUMERO_SPAZI_DADI_P_TURNO 7
	#define LANCIO_PRIMO_TURNO 0
	int lancio_1, lancio_2;
	lancio_1 = leggere_dado_giocatore (giocatore_corrente, PRIMO_DADO);
	lancio_2 = leggere_dado_giocatore (giocatore_corrente, SECONDO_DADO);
	if ((lancio_1 == LANCIO_PRIMO_TURNO) && (lancio_2 == LANCIO_PRIMO_TURNO)) {
		stampare_dadi_precedenti_nulli (NUMERO_SPAZI_DADI_P_TURNO);
	} else {
		stampare_dadi_precedenti (lancio_1, lancio_2);
	}
}
void stampare_inizio_primo_turno (struct partita partita_letta) {
	#define COD_MESSAGGIO14 14
	int turno_giocatore;
	stampare_messaggio (FILE_MESSAGGI, COD_MESSAGGIO14);
	turno_giocatore = leggere_turno_giocatore (partita_letta);
	stampare_dati_giocatore (leggere_giocatore (partita_letta, turno_giocatore));
}
struct partita gestire_scelta_lancio_dadi (struct partita partita_letta) {
	#define PARTITA 0
	int lancio_1, lancio_2;
	lancio_1 = 0;
	lancio_2 = 0;
	struct giocatore giocatore_corrente;
	giocatore_corrente = leggere_giocatore (partita_letta, leggere_turno_giocatore (partita_letta));
	srand(time(NULL));
	lancio_1 = lanciare_dadi (LANCIO_MINIMO_SINGOLO, LANCIO_MASSIMO_SINGOLO);
	lancio_2 = lanciare_dadi (LANCIO_MINIMO_SINGOLO, LANCIO_MASSIMO_SINGOLO);
	giocatore_corrente = scrivere_dado_giocatore (giocatore_corrente, lancio_1, PRIMO_DADO);
	giocatore_corrente = scrivere_dado_giocatore (giocatore_corrente, lancio_2, SECONDO_DADO);
	partita_letta = scrivere_giocatore (partita_letta, giocatore_corrente, leggere_turno_giocatore (partita_letta));
	return partita_letta;
}
struct partita azzerare_dadi_giocatori (struct partita partita_letta) {
	int i;
	i = 1;
	struct giocatore giocatore_corrente;
	while (i <= leggere_numero_giocatori (partita_letta)) {
		giocatore_corrente = leggere_giocatore (partita_letta,i);
		giocatore_corrente = scrivere_dado_giocatore (giocatore_corrente, VALORE_NULLO, PRIMO_DADO);
		giocatore_corrente = scrivere_dado_giocatore (giocatore_corrente, VALORE_NULLO, SECONDO_DADO);
		partita_letta = scrivere_giocatore (partita_letta, giocatore_corrente, i);
		i++;
	}
	return partita_letta;
}
struct partita controllare_lanci (struct partita partita_letta) {
	#define CONTROLLO_CORRETTO 0
	#define CONTROLLO_ERRATO 1
	#define AGGIORNA_TURNO 1
	int i,controllo, lancio_corrente, lancio_analizzare;
	struct giocatore giocatore_corrente;
	struct giocatore giocatore_analizzare;
	giocatore_analizzare = leggere_giocatore (partita_letta, leggere_turno_giocatore (partita_letta));
	lancio_analizzare = leggere_dado_giocatore (giocatore_analizzare, PRIMO_DADO) + leggere_dado_giocatore (giocatore_analizzare, SECONDO_DADO);
	i = leggere_turno_giocatore (partita_letta) - 1;
	controllo = CONTROLLO_CORRETTO;
	while ((i > VALORE_NULLO) && (controllo == CONTROLLO_CORRETTO)) {
		giocatore_corrente = leggere_giocatore (partita_letta, i);
		lancio_corrente = leggere_dado_giocatore (giocatore_corrente, PRIMO_DADO) + leggere_dado_giocatore(giocatore_corrente, SECONDO_DADO);
		if(lancio_analizzare == lancio_corrente) {
			controllo = CONTROLLO_ERRATO;
		}
		i--;
	}
	if(controllo == CONTROLLO_CORRETTO) {
		partita_letta = scrivere_turno_giocatore (partita_letta, leggere_turno_giocatore(partita_letta) + AGGIORNA_TURNO);
	}
	return partita_letta;
}
struct partita trovare_massimo_turno (struct partita partita_letta) {
	int valore_massimo, indice_massimo, i, valore_corrente;
	struct giocatore giocatore_corrente;
	i = 1;
	giocatore_corrente = leggere_giocatore (partita_letta, i);
	valore_massimo = leggere_dado_giocatore (giocatore_corrente, PRIMO_DADO) + leggere_dado_giocatore (giocatore_corrente, SECONDO_DADO);
	indice_massimo = i;
	i++;
	while (i <= leggere_numero_giocatori (partita_letta)){
		giocatore_corrente = leggere_giocatore (partita_letta, i);
		valore_corrente = leggere_dado_giocatore (giocatore_corrente, PRIMO_DADO) + leggere_dado_giocatore (giocatore_corrente, SECONDO_DADO);
		if (valore_massimo < valore_corrente) {
			valore_massimo = valore_corrente;
			indice_massimo = i;
		}
		i++;
	}
	partita_letta = scrivere_turno_giocatore (partita_letta, indice_massimo);
	return partita_letta;
}

//GIOCARE PARTITA FUNZIONE
struct partita giocare_partita (struct partita partita_letta) {
	#define PARTITA 0
	const char *FILE_MENU_VITTORIA = "menu_salvataggi_vittoria.txt";
	if (leggere_stato_partita (partita_letta) == PARTITA) {
		while ((calcolare_vittoria (partita_letta) == PARTITA) && (leggere_stato_partita (partita_letta) == PARTITA)) {
			stampare_grafica_partita (partita_letta);
			partita_letta = controllare_menu_partita (partita_letta);
		}
		if ((calcolare_vittoria (partita_letta) != PARTITA) && (leggere_stato_partita (partita_letta) == PARTITA)) {
			stampare_grafica_partita_fine (partita_letta);
			partita_letta = gestire_menu_salvataggi_vittoria (partita_letta, FILE_MENU_VITTORIA);
		}
	}
	return partita_letta;
}
struct partita gestire_menu_salvataggi_vittoria (struct partita partita_letta, const char nome_file_vittoria[]) {
	int scelta_utente;
	stampare_file (nome_file_vittoria);
	scelta_utente = controllare_scelta_intero (FINE_ESCI, SALVA_PARTITA_VITTORIA);
	partita_letta = controllare_menu_salvataggi_vittoria (partita_letta, scelta_utente);
	return partita_letta;
}
struct partita controllare_menu_salvataggi_vittoria (struct partita partita_letta, int scelta_utente) {
	#define STATO_SALVATAGGIO_VITTORIA 1
	if (scelta_utente == SALVA_PARTITA_VITTORIA) {
		partita_letta = scrivere_stato_partita (partita_letta, STATO_SALVATAGGIO_VITTORIA);
	}
	return partita_letta;
}
void stampare_grafica_partita (struct partita partita_letta) {
	stampare_carattere (FINE_RIGA);
	stampare_intestazione_gioco (FILE_MESSAGGI);
	stampare_carattere (FINE_RIGA);
	stampare_percorso (partita_letta);
	stampare_legenda (partita_letta);
}
void stampare_grafica_partita_fine (struct partita partita_letta) {
	stampare_carattere (FINE_RIGA);
	stampare_intestazione_gioco (FILE_MESSAGGI);
	stampare_carattere (FINE_RIGA);
	stampare_percorso (partita_letta);
	stampare_vincitore (partita_letta);
}
void stampare_vincitore (struct partita partita_letta) {
	#define COD_MESSAGGIO21 21
	struct giocatore giocatore_vincitore;
	stampare_messaggio (FILE_MESSAGGI, COD_MESSAGGIO21);
	giocatore_vincitore = calcolare_giocatore_vincitore(partita_letta);
	stampare_dati_giocatore (giocatore_vincitore);
}
void stampare_dati_giocatore (struct giocatore giocatore_corrente) {
	stampare_nome_giocatore_evidenziato(giocatore_corrente);
	stampare_pedina(giocatore_corrente);
	stampare_carattere(FINE_RIGA);
}
struct giocatore calcolare_giocatore_vincitore (struct partita partita_letta) {
	#define NO_TROVATO 0
	#define TROVATO 1
	struct giocatore giocatore_vincitore;
	struct percorso percorso_oca;
	int i, esito_controllo;
	percorso_oca = leggere_percorso (partita_letta);
	i = 1;
	esito_controllo = NO_TROVATO;
	while ((i <= leggere_numero_giocatori (partita_letta)) && (esito_controllo == NO_TROVATO)) {
		giocatore_vincitore = leggere_giocatore (partita_letta,i);
		if (leggere_posizione_casella (giocatore_vincitore) == leggere_dimensione (percorso_oca)) {
			esito_controllo = TROVATO;
		}
		i++;
	}
	return giocatore_vincitore;
}
void stampare_intestazione_tabella (const char nome_file[]) {
	stampare_carattere (FINE_RIGA);
	FILE *intestazione;
	if ((intestazione = fopen (nome_file,"r")) == NULL) {
			printf ("Errore nell'apertura del file \n");
	} else {
		char carattere;
		while( (carattere = getc (intestazione)) != EOF) {
			stampare_carattere (carattere);
		}
		fclose (intestazione);
	}
}
int calcolare_numero_spazi_nome (char nome_giocatore[], int totale_caselle) {
	int numero_spazi;
	numero_spazi = totale_caselle - leggere_dimensione_stringa (nome_giocatore);
	return numero_spazi;
}
struct partita controllare_menu_partita (struct partita partita_letta) {
	const char *FILE_PARTITA = "menu_partita.txt";
	int scelta_utente;
	stampare_file (FILE_PARTITA);
	scelta_utente = controllare_scelta_intero (ABBANDONA_PARTITA, SALVA_PARTITA);
	partita_letta = gestire_menu_partita (partita_letta, scelta_utente);
	return partita_letta;
}
void stampare_file (const char nome_file[]) {
	FILE *file_leggere;
	stampare_carattere (FINE_RIGA);
	if ((file_leggere = fopen (nome_file,"r")) == NULL) {
			printf ("Errore nell'apertura del file \n");
	} else {
		char carattere;
		while ((carattere = getc (file_leggere)) != EOF) {
			stampare_carattere (carattere);
		}
		fclose (file_leggere);
	}
}
struct partita gestire_menu_partita (struct partita partita_letta, int scelta_utente) {
	if (scelta_utente == LANCIA_DADI) {
		partita_letta = gestire_stato_giocatore (partita_letta);
		partita_letta = aggiornare_turno (partita_letta);
	} else if (scelta_utente == SALVA_PARTITA) {
		partita_letta = scrivere_stato_partita(partita_letta, STATO_SALVA_PARTITA);
	} else if (scelta_utente == ABBANDONA_PARTITA) {
		partita_letta = scrivere_stato_partita(partita_letta, STATO_ABBANDONA_PARTITA);
	}
	return partita_letta;
}
int calcolare_vittoria (struct partita partita_letta) {
	#define NO_VITTORIA 0
	#define VITTORIA 1
	struct giocatore giocatore_corrente;
	struct percorso percorso_oca;
	percorso_oca = leggere_percorso (partita_letta);
	int i, esito_controllo;
	esito_controllo = NO_VITTORIA;
	i = 1;
	while ((i <= leggere_numero_giocatori (partita_letta)) && (esito_controllo == NO_VITTORIA)) {
		giocatore_corrente = leggere_giocatore (partita_letta,i);
		if (leggere_posizione_casella (giocatore_corrente) == leggere_dimensione (percorso_oca)) {
			esito_controllo = VITTORIA;
		}
		i++;
	}
	return esito_controllo;
}
struct partita gestire_stato_giocatore (struct partita partita_letta) {
	#define STATO_LIBERO 0
	#define STATO_BLOCCATO 1
	#define STATO_PRIGIONE_POZZO 2
	struct giocatore giocatore_corrente;
	int turno_giocatore;
	turno_giocatore = leggere_turno_giocatore (partita_letta);
	giocatore_corrente = leggere_giocatore (partita_letta, turno_giocatore);
	if (leggere_stato(giocatore_corrente) == STATO_LIBERO){
		partita_letta = gestire_turno(partita_letta);
	} else if (leggere_stato (giocatore_corrente) == STATO_BLOCCATO){
		partita_letta = gestire_blocco_casella_locanda (partita_letta);
	} else if (leggere_stato (giocatore_corrente) == STATO_PRIGIONE_POZZO){
		partita_letta = gestire_blocco_casella_pozzo_prigione (partita_letta);
	}
	return partita_letta;
}
struct partita gestire_turno (struct partita partita_letta) {
	int lancio_dadi;
	struct giocatore giocatore_corrente;
	int turno_giocatore;
	turno_giocatore = leggere_turno_giocatore (partita_letta);
	srand(time(NULL));
	partita_letta = gestire_scelta_lancio_dadi (partita_letta);
	lancio_dadi = controllare_primo_lancio (partita_letta);
	partita_letta = controllare_uscita_prigione_pozzo (partita_letta, lancio_dadi);
	giocatore_corrente = gestire_caselle_speciali (partita_letta, lancio_dadi);
	partita_letta = scrivere_giocatore (partita_letta, giocatore_corrente, turno_giocatore);
	partita_letta = controllare_superamento_novanta (partita_letta, lancio_dadi);
	return partita_letta;
}
int controllare_primo_lancio (struct partita partita_letta) {
	#define PRIMO_LANCIO 0
	int lancio_dadi, turno_giocatore, lancio_1, lancio_2;
	struct giocatore giocatore_corrente;
	struct percorso percorso_oca;
	percorso_oca = leggere_percorso (partita_letta);
	turno_giocatore = leggere_turno_giocatore (partita_letta);
	giocatore_corrente = leggere_giocatore (partita_letta, turno_giocatore);
	lancio_1 = leggere_dado_giocatore (giocatore_corrente, PRIMO_DADO);
	lancio_2 = leggere_dado_giocatore (giocatore_corrente, SECONDO_DADO);
	if (leggere_numero_lanci_dadi (giocatore_corrente) == PRIMO_LANCIO){
		lancio_dadi = controllare_nove_primo_lancio (percorso_oca, lancio_1, lancio_2);
	} else {
		lancio_dadi = lancio_1 + lancio_2;
	}
	return lancio_dadi;
}
int controllare_nove_primo_lancio (struct percorso percorso_oca, int lancio_1, int lancio_2) {
	int lancio_dadi, casella_arrivo_1, casella_arrivo_2;
	lancio_dadi = lancio_1 + lancio_2;
	#define CONDIZIONE_1 3
	#define CONDIZIONE_2 6
	#define CONDIZIONE_3 4
	#define CONDIZIONE_4 5
	#define CASELLA_ARRIVO_1 26
	#define CASELLA_ARRIVO_2 53
	casella_arrivo_1 = calcolare_posizione (CASELLA_ARRIVO_1, LUNGHEZZA_MAX, leggere_dimensione (percorso_oca));
	casella_arrivo_2 = calcolare_posizione (CASELLA_ARRIVO_2, LUNGHEZZA_MAX, leggere_dimensione (percorso_oca));
	if (((lancio_1 == CONDIZIONE_1) && (lancio_2 == CONDIZIONE_2)) || ((lancio_1 == CONDIZIONE_2) && (lancio_2 == CONDIZIONE_1))) {
		lancio_dadi = casella_arrivo_1;
	} else if (((lancio_1 == CONDIZIONE_3) && (lancio_2 == CONDIZIONE_4)) || ((lancio_1 == CONDIZIONE_4) && (lancio_2 == CONDIZIONE_3))) {
		lancio_dadi = casella_arrivo_2;
	}
	return lancio_dadi;
}
struct partita controllare_uscita_prigione_pozzo (struct partita partita_letta, int lancio_dadi) {
	struct giocatore giocatore_corrente;
	#define STATO_LIBERO 0
	#define STATO_PRIGIONE_POZZO 2
	#define LANCIO_DADI 1
	#define LANCIO_1 5
	#define LANCIO_2 7
	int turno_giocatore;
	turno_giocatore = leggere_turno_giocatore (partita_letta);
	giocatore_corrente = leggere_giocatore (partita_letta, turno_giocatore);
	if (leggere_stato (giocatore_corrente) == STATO_PRIGIONE_POZZO) {
		if ((lancio_dadi == LANCIO_1) || (lancio_dadi == LANCIO_2)) {
			giocatore_corrente = scrivere_stato (giocatore_corrente, STATO_LIBERO);
			giocatore_corrente = scrivere_posizione_casella (giocatore_corrente, (leggere_posizione_casella (giocatore_corrente) + lancio_dadi));
			giocatore_corrente = scrivere_numero_lanci_dadi (giocatore_corrente, leggere_numero_lanci_dadi (giocatore_corrente) + LANCIO_DADI);
		}
	}else{
		giocatore_corrente = scrivere_posizione_casella (giocatore_corrente, (leggere_posizione_casella (giocatore_corrente) + lancio_dadi));
		giocatore_corrente = scrivere_numero_lanci_dadi (giocatore_corrente, leggere_numero_lanci_dadi (giocatore_corrente) + LANCIO_DADI);
	}
	partita_letta = scrivere_giocatore (partita_letta, giocatore_corrente, turno_giocatore);
	return partita_letta;
}
struct partita aggiornare_turno (struct partita partita_letta) {
	#define POSIZIONE_SUCCESSIVA 1
	if (leggere_turno_giocatore (partita_letta) == leggere_numero_giocatori (partita_letta)) {
		partita_letta = scrivere_turno_giocatore (partita_letta, POSIZIONE_SUCCESSIVA);
	} else {
		partita_letta = scrivere_turno_giocatore (partita_letta, leggere_turno_giocatore (partita_letta) + POSIZIONE_SUCCESSIVA);
	}
	return partita_letta;
}
int calcolare_turno_precedente (struct partita partita_letta) {
	#define POSIZIONE_PRECEDENTE 1
	int turno_precendete;
	if (leggere_turno_giocatore (partita_letta) == POSIZIONE_PRECEDENTE) {
		turno_precendete = leggere_numero_giocatori (partita_letta);
	} else {
		turno_precendete = leggere_turno_giocatore (partita_letta) - POSIZIONE_PRECEDENTE;
	}
	return turno_precendete;
}
struct partita controllare_superamento_novanta (struct partita partita_letta, int lancio_dadi) {
	struct giocatore giocatore_corrente;
	struct percorso percorso_oca;
	int turno_giocatore;
	turno_giocatore = leggere_turno_giocatore (partita_letta);
	giocatore_corrente = leggere_giocatore (partita_letta, turno_giocatore);
	percorso_oca = leggere_percorso (partita_letta);
	int sforamento;
	if(leggere_posizione_casella (giocatore_corrente) > leggere_dimensione (percorso_oca)) {
		sforamento = leggere_posizione_casella (giocatore_corrente) - leggere_dimensione (percorso_oca);
		giocatore_corrente = scrivere_posizione_casella (giocatore_corrente, (leggere_dimensione(percorso_oca)- sforamento));
	}
	partita_letta = scrivere_giocatore (partita_letta, giocatore_corrente, turno_giocatore);
	return partita_letta;
}

//CASELLE SPECIALI FUNZIONI
struct partita gestire_blocco_casella_locanda (struct partita partita_letta) {
	#define TURNO 1
	#define VALORE_NULLO 0
	struct giocatore giocatore_corrente;
	int turno_giocatore;
	turno_giocatore = leggere_turno_giocatore (partita_letta);
	giocatore_corrente = leggere_giocatore (partita_letta, turno_giocatore);
	giocatore_corrente = scrivere_numero_turni_blocco (giocatore_corrente, leggere_numero_turni_blocco (giocatore_corrente) - TURNO);
	if(leggere_numero_turni_blocco (giocatore_corrente) == VALORE_NULLO){
		giocatore_corrente = scrivere_stato (giocatore_corrente, VALORE_NULLO);
	}
	partita_letta = scrivere_giocatore (partita_letta, giocatore_corrente, turno_giocatore);
	return partita_letta;
}
struct partita gestire_blocco_casella_pozzo_prigione (struct partita partita_letta){
	#define SBLOCCATO 0
	struct giocatore giocatore_corrente;
	int turno_giocatore;
	turno_giocatore = leggere_turno_giocatore (partita_letta);
	giocatore_corrente = leggere_giocatore (partita_letta, turno_giocatore);
	if (controllare_presenza_giocatori (partita_letta) == SBLOCCATO){
		giocatore_corrente = scrivere_stato (giocatore_corrente, SBLOCCATO);
		partita_letta = scrivere_giocatore (partita_letta, giocatore_corrente, turno_giocatore);
		partita_letta = gestire_turno (partita_letta);
	} else {
		partita_letta = gestire_turno (partita_letta);
	}
	return partita_letta;
}
int controllare_presenza_giocatori (struct partita partita_letta) {
	#define STATO_LIBERO 0
	#define STATO_BLOCCATO 1
	int i,risultato_controllo;
	i = 1;
	int turno_giocatore;
	turno_giocatore = leggere_turno_giocatore (partita_letta);
	struct giocatore giocatore_corrente;
	struct giocatore giocatore_esaminato;
	risultato_controllo = STATO_BLOCCATO;
	giocatore_corrente = leggere_giocatore (partita_letta, turno_giocatore);
	while ((i <= leggere_numero_giocatori (partita_letta)) && (risultato_controllo == STATO_BLOCCATO)) {
		if (i != turno_giocatore) {
			giocatore_esaminato = leggere_giocatore (partita_letta, i);
			if (leggere_posizione_casella (giocatore_corrente) == leggere_posizione_casella (giocatore_esaminato)) {
				risultato_controllo = STATO_LIBERO;
			}
		}
		i++;
	}
	return risultato_controllo;
}
struct giocatore gestire_caselle_speciali (struct partita partita_letta, int lancio_dadi) {
	int casella_giocatore_corrente;
	struct giocatore giocatore_corrente;
	int turno_giocatore;
	turno_giocatore = leggere_turno_giocatore (partita_letta);
	casella_giocatore_corrente = ricavare_casella_giocatore (partita_letta);
	giocatore_corrente = leggere_giocatore (partita_letta, turno_giocatore);
	giocatore_corrente = controllare_caselle_speciali (partita_letta, casella_giocatore_corrente, lancio_dadi);
	return giocatore_corrente;
}
int ricavare_casella_giocatore (struct partita partita_letta) {
	struct giocatore giocatore_corrente;
	struct percorso percorso_oca;
	int casella_giocatore_corrente;
	int turno_giocatore;
	turno_giocatore = leggere_turno_giocatore (partita_letta);
	giocatore_corrente = leggere_giocatore (partita_letta, turno_giocatore);
	percorso_oca = leggere_percorso (partita_letta);
	casella_giocatore_corrente = leggere_casella (percorso_oca, leggere_posizione_casella (giocatore_corrente));
	return casella_giocatore_corrente;
}
struct giocatore controllare_caselle_speciali (struct partita partita_letta, int casella_giocatore_corrente, int lancio_dadi) {
	struct giocatore giocatore_corrente;
	int turno_giocatore;
	turno_giocatore = leggere_turno_giocatore (partita_letta);
	giocatore_corrente = leggere_giocatore (partita_letta, turno_giocatore);
	if ((casella_giocatore_corrente == COD_OCA) || (casella_giocatore_corrente == COD_PONTE)){
		giocatore_corrente = gestire_casella_oca_ponte (partita_letta, lancio_dadi);
	} else if (casella_giocatore_corrente == COD_LABIRINTO) {
		giocatore_corrente = gestire_casella_labirinto (partita_letta,lancio_dadi);
	} else if (casella_giocatore_corrente == COD_POZZO || casella_giocatore_corrente == COD_PRIGIONE) {
		giocatore_corrente = gestire_casella_pozzo_prigione (giocatore_corrente);
	} else if (casella_giocatore_corrente == COD_LOCANDA) {
		giocatore_corrente = gestire_casella_locanda (giocatore_corrente);
	} else if (casella_giocatore_corrente == COD_SCHELETRO) {
		giocatore_corrente = gestire_casella_scheletro (giocatore_corrente);
	}
	return giocatore_corrente;
}
struct giocatore gestire_casella_oca_ponte (struct partita partita_letta, int lancio_dadi) {
	int turno_giocatore;
	struct giocatore giocatore_corrente;
	turno_giocatore = leggere_turno_giocatore (partita_letta);
	giocatore_corrente = leggere_giocatore (partita_letta, turno_giocatore);
	giocatore_corrente = scrivere_posizione_casella (giocatore_corrente, leggere_posizione_casella(giocatore_corrente) + lancio_dadi);
	partita_letta = scrivere_giocatore (partita_letta, giocatore_corrente, turno_giocatore);
	giocatore_corrente = gestire_caselle_speciali (partita_letta, lancio_dadi);
	return giocatore_corrente;
}
struct giocatore gestire_casella_labirinto (struct partita partita_letta, int lancio_dadi) {
	#define CASELLA 33
	struct giocatore giocatore_corrente;
	int casella_arrivo, turno_giocatore;
	turno_giocatore = leggere_turno_giocatore (partita_letta);
	giocatore_corrente = leggere_giocatore (partita_letta, turno_giocatore);
	casella_arrivo = calcolare_posizione (CASELLA, LUNGHEZZA_MAX, leggere_dimensione(leggere_percorso (partita_letta)));
	giocatore_corrente = scrivere_posizione_casella (giocatore_corrente, casella_arrivo);
	partita_letta = scrivere_giocatore (partita_letta, giocatore_corrente, turno_giocatore);
	giocatore_corrente = gestire_caselle_speciali (partita_letta, lancio_dadi);
	return giocatore_corrente;
}
struct giocatore gestire_casella_pozzo_prigione (struct giocatore giocatore_corrente) {
	#define STATO_PRIGIONE_POZZO 2
	giocatore_corrente = scrivere_stato (giocatore_corrente, STATO_PRIGIONE_POZZO);
	return giocatore_corrente;
}
struct giocatore gestire_casella_locanda (struct giocatore giocatore_corrente) {
	#define STATO_BLOCCATO 1
	#define NUMERO_TURNI 3
	giocatore_corrente = scrivere_stato (giocatore_corrente, STATO_BLOCCATO);
	giocatore_corrente = scrivere_numero_turni_blocco (giocatore_corrente, NUMERO_TURNI);
	return giocatore_corrente;
}
struct giocatore gestire_casella_scheletro (struct giocatore giocatore_corrente) {
	#define CASELLA_INIZIALE 1
	giocatore_corrente = scrivere_posizione_casella (giocatore_corrente, CASELLA_INIZIALE);
	return giocatore_corrente;
 }

//STAMPARE LEGENDA FUNZIONI
void stampare_legenda (struct partita partita_letta) {
	const char *FILE_STAMPARE_LEGENDA = "file_stampare_legenda_gioco.txt";
	stampare_intestazione_legenda (FILE_STAMPARE_LEGENDA);
	stampare_contenuto_legenda (partita_letta, FILE_STAMPARE_LEGENDA);
}
void stampare_intestazione_legenda (const char file_stampa_legenda[]) {
	#define PRIMA_RIGA_LEGENDA 1
	#define SECONDA_RIGA_LEGENDA 2
	stampare_struttura_tabella (file_stampa_legenda, PRIMA_RIGA_LEGENDA);
	stampare_struttura_tabella (file_stampa_legenda, SECONDA_RIGA_LEGENDA);
}
void stampare_contenuto_legenda (struct partita partita_letta, const char file_stampa_legenda[]) {
	#define NUMERO_SPAZI_LEGENDA 14
	#define SECONDA_CASELLA_SPACIALE 4
	int i;
	i = 1;
	struct percorso percorso_oca;
	percorso_oca = leggere_percorso (partita_letta);
	while (i <= NUMERO_GIOCATORI_MAX) {
		stampare_spazi(NUMERO_SPAZI_LEGENDA,SPAZIO);
		stampare_giocatore_legenda (partita_letta, i, file_stampa_legenda);
		stampare_caselle_speciali_legenda (percorso_oca, i);
		stampare_caselle_speciali_legenda (percorso_oca, i + SECONDA_CASELLA_SPACIALE);
		stampare_fine_riga_legenda (i);
		i++;
	}
}
void stampare_fine_riga_legenda (int posizione) {
	if(posizione != NUMERO_GIOCATORI_MAX) {
		stampare_carattere (FINE_RIGA);
	}
}
void stampare_giocatore_legenda (struct partita partita_letta, int posizione, const char file_stampa_legenda[]) {
	#define TERZA_RIGA_LEGENDA 3
	if (posizione <= leggere_numero_giocatori (partita_letta)) {
		stampare_giocatore_pieno_legenda (partita_letta,posizione);
	} else {
		stampare_messaggio (file_stampa_legenda, TERZA_RIGA_LEGENDA);
	}
}
void stampare_giocatore_pieno_legenda (struct partita partita_letta, int posizione) {
	struct giocatore giocatore_corrente;
	int turno_giocatore,turno_precedente;
	turno_precedente = calcolare_turno_precedente (partita_letta);
	turno_giocatore = leggere_turno_giocatore (partita_letta);
	giocatore_corrente = leggere_giocatore (partita_letta, posizione);
	stampare_turno_giocatore_legenda (giocatore_corrente, turno_giocatore, posizione);
	stampare_pedina (giocatore_corrente);
	stampare_casella_giocatori_legenda (giocatore_corrente);
	stampare_dadi_legenda (giocatore_corrente, turno_precedente, posizione);
}
void stampare_turno_giocatore_legenda (struct giocatore giocatore_corrente, int turno_giocatore, int posizione) {
	stampare_carattere(TRATTINO_VERTICALE);
	if (turno_giocatore == posizione) {
		stampare_nome_giocatore_evidenziato (giocatore_corrente);
	} else {
		stampare_nome_giocatore (giocatore_corrente);
	}
}
void stampare_nome_giocatore (struct giocatore giocatore_corrente) {
	char nome_giocatore[100];
	#define NUMERO_SPAZI_NOME_LEGENDA 6
	leggere_nome_giocatore (giocatore_corrente, nome_giocatore);
	stampare_stringa_caratteri (nome_giocatore);
	stampare_spazi (calcolare_numero_spazi_nome (nome_giocatore ,NUMERO_SPAZI_NOME_LEGENDA), SPAZIO);
}
void stampare_nome_giocatore_evidenziato (struct giocatore giocatore_corrente) {
	char nome_giocatore[100];
	#define NUMERO_SPAZI_NOME_LEGENDA 6
	leggere_nome_giocatore (giocatore_corrente, nome_giocatore);
	stampare_stringa_caratteri_blu (nome_giocatore);
	stampare_spazi(calcolare_numero_spazi_nome (nome_giocatore, NUMERO_SPAZI_NOME_LEGENDA),SPAZIO);
}
void stampare_pedina (struct giocatore giocatore_corrente) {
	stampare_carattere (TRATTINO_VERTICALE);
	stampare_carattere_rosso (leggere_carattere_pedina (giocatore_corrente));
	stampare_carattere (TRATTINO_VERTICALE);
}
void stampare_casella_giocatori_legenda (struct giocatore giocatore_corrente){
	#define NUMERO_VALORI_CASELLA 2
	stampare_stringa_caratteri (SPAZIO);
	stampare_intero (leggere_posizione_casella (giocatore_corrente));
	stampare_spazi (calcolare_numero_spazi (leggere_posizione_casella (giocatore_corrente), NUMERO_VALORI_CASELLA), SPAZIO);
}
void stampare_dadi_legenda (struct giocatore giocatore_corrente, int turno_precedente, int posizione) {
	#define NUMERO_SPAZI_TURNO 7
	int lancio_1, lancio_2;
	lancio_1 = leggere_dado_giocatore (giocatore_corrente, PRIMO_DADO);
	lancio_2 = leggere_dado_giocatore (giocatore_corrente, SECONDO_DADO);
	if ((turno_precedente == posizione) && (lancio_1 != VALORE_NULLO) && (lancio_2 != VALORE_NULLO)) {
		stampare_dadi_precedenti(lancio_1, lancio_2);
	} else {
		stampare_dadi_precedenti_nulli (NUMERO_SPAZI_TURNO);
	}
	stampare_carattere (TRATTINO_VERTICALE);
}
void stampare_dadi_precedenti (int primo_dado, int secondo_dado) {
	#define NUMERO_SPAZI_DADI_LEGENDA 3
	stampare_stringa_caratteri (SPAZIO);
	stampare_carattere (TRATTINO_VERTICALE);
	stampare_stringa_caratteri (SPAZIO);
	stampare_intero (primo_dado);
	stampare_spazi (NUMERO_SPAZI_DADI_LEGENDA, SPAZIO);
	stampare_intero (secondo_dado);
	stampare_stringa_caratteri (SPAZIO);
	stampare_carattere (TRATTINO_VERTICALE);
}
void stampare_dadi_precedenti_nulli (int numero_spazi) {
	stampare_stringa_caratteri (SPAZIO);
	stampare_carattere (TRATTINO_VERTICALE);
	stampare_spazi (numero_spazi,SPAZIO);
	stampare_carattere (TRATTINO_VERTICALE);
}
void stampare_caselle_speciali_legenda (struct percorso percorso_oca, int posizione) {
	int casella_speciale;
	if (posizione == COD_OCA) {
		stampare_caselle_oca_legenda (COD_OCA);
	} else if (posizione == COD_PONTE) {
		casella_speciale = calcolare_casella_speciale_legenda (percorso_oca, COD_PONTE);
		stampare_casella_speciale_legenda (casella_speciale, COD_PONTE);
	} else if (posizione == COD_LOCANDA) {
		casella_speciale = calcolare_casella_speciale_legenda (percorso_oca, COD_LOCANDA);
		stampare_casella_speciale_legenda (casella_speciale, COD_LOCANDA);
	} else if (posizione == COD_POZZO) {
		casella_speciale = calcolare_casella_speciale_legenda (percorso_oca, COD_POZZO);
		stampare_casella_speciale_legenda (casella_speciale, COD_POZZO);
	} else if (posizione == COD_LABIRINTO) {
		casella_speciale = calcolare_casella_speciale_legenda (percorso_oca, COD_LABIRINTO);
		stampare_casella_speciale_legenda (casella_speciale, COD_LABIRINTO);
	} else if (posizione == COD_PRIGIONE) {
		casella_speciale = calcolare_casella_speciale_legenda (percorso_oca, COD_PRIGIONE);
		stampare_casella_speciale_legenda (casella_speciale, COD_PRIGIONE);
	} else if (posizione == COD_SCHELETRO) {
		casella_speciale = calcolare_casella_speciale_legenda (percorso_oca, COD_SCHELETRO);
		stampare_casella_speciale_legenda (casella_speciale, COD_SCHELETRO);
	} else if (posizione == COD_FINE) {
		casella_speciale = calcolare_casella_speciale_legenda (percorso_oca, COD_FINE);
		stampare_casella_speciale_legenda (casella_speciale, COD_FINE);
	}
}
int calcolare_casella_speciale_legenda (struct percorso percorso_oca, int cod_casella_speciale) {
	#define CASELLA_NULLA 0
	int i, casella_speciale;
	i=1;
	casella_speciale = CASELLA_NULLA;
	while ((i <= leggere_dimensione (percorso_oca)) && (casella_speciale == CASELLA_NULLA)) {
		if (leggere_casella(percorso_oca, i) == cod_casella_speciale) {
			casella_speciale = i;
		}
		i++;
	}
	return casella_speciale;
}
void stampare_casella_speciale_legenda (int casella, int codice_messaggio) {
	#define NUMERO_SPAZI_CASELLA_SPECIALE 2
	stampare_messaggio (FILE_MESSAGGI, codice_messaggio);
	stampare_intero (casella);
	stampare_spazi (calcolare_numero_spazi (casella, NUMERO_SPAZI_CASELLA_SPECIALE), SPAZIO);
	stampare_carattere (TRATTINO_VERTICALE);
}
void stampare_caselle_oca_legenda (int cod_stampa) {
	stampare_messaggio (FILE_MESSAGGI, cod_stampa);
	stampare_carattere (TRATTINO_VERTICALE);
}
void stampare_messaggio (const char nome_file[], int cod_stampa) {
	char stringa_stampare[DIMENSIONE_STRINGA_MESSAGGI];
	leggere_riga_file (stringa_stampare, nome_file, cod_stampa);
	stampare_stringa_caratteri (stringa_stampare);
}
void stampare_messaggio_evidenziato (const char nome_file[], int cod_stampa) {
	char stringa_stampare[DIMENSIONE_STRINGA_MESSAGGI];
	leggere_riga_file (stringa_stampare, nome_file, cod_stampa);
	stampare_stringa_caratteri_blu (stringa_stampare);
}
void stampare_struttura_tabella (const char nome_file[], int cod_stampa) {
	stampare_messaggio (nome_file, cod_stampa);
	stampare_carattere (FINE_RIGA);
}
int calcolare_numero_spazi (int numero, int totale_caselle) {
	int numero_spazi, cifre;
	numero_spazi = 0;
	cifre = calcolare_numero_cifre (numero);
	numero_spazi = totale_caselle - cifre;
	return numero_spazi;
}
int calcolare_numero_cifre (int numero) {
	#define NUMERO_VALORI_NUMERO 10
	int numero_cifre, numero_valori;
	numero_cifre = 1;
	numero_valori = NUMERO_VALORI_NUMERO;
	while (numero >= numero_valori) {
		numero_valori = numero_valori * NUMERO_VALORI_NUMERO;
		numero_cifre++;
	}
	return numero_cifre;
}
int leggere_dimensione_stringa (char stringa_caratteri[]) {
	int dimensione;
	dimensione = 0;
	while (stringa_caratteri[dimensione] != FINE_STRINGA) {
		dimensione = dimensione + 1;
	}
	return dimensione;
}

//GESTIRE PARTITA FUNZIONI
struct giocatore leggere_giocatore (struct partita partita_corrente, int posizione) {
	struct giocatore giocatore_corrente;
	giocatore_corrente = partita_corrente.giocatori[posizione];
	return giocatore_corrente;
}
struct partita scrivere_giocatore (struct partita partita_corrente, struct giocatore giocatore_corrente, int posizione) {
	partita_corrente.giocatori[posizione] = giocatore_corrente;
	return partita_corrente;
}
int leggere_numero_giocatori (struct partita partita_corrente) {
	int numero_giocatori;
	numero_giocatori = partita_corrente.numero_giocatori;
	return numero_giocatori;
}
struct partita scrivere_numero_giocatori (struct partita partita_corrente, int numero_giocatori) {
	partita_corrente.numero_giocatori = numero_giocatori;
	return partita_corrente;
}
int leggere_turno_giocatore (struct partita partita_corrente) {
	int turno_giocatore;
	turno_giocatore = partita_corrente.turno_giocatore;
	return turno_giocatore;
}
struct partita scrivere_turno_giocatore (struct partita partita_corrente, int turno_giocatore) {
	partita_corrente.turno_giocatore = turno_giocatore;
	return partita_corrente;
}
int leggere_stato_partita (struct partita partita_corrente) {
	int stato_partita;
	stato_partita = partita_corrente.stato_partita;
	return stato_partita;
}
struct partita scrivere_stato_partita (struct partita partita_corrente, int stato_partita) {
	partita_corrente.stato_partita = stato_partita;
	return partita_corrente;
}
struct percorso leggere_percorso (struct partita partita_corrente) {
	struct percorso percorso_oca;
	percorso_oca = partita_corrente.percorso_oca;
	return percorso_oca;
}
struct partita scrivere_percorso (struct partita partita_corrente, struct percorso percorso_oca) {
	partita_corrente.percorso_oca = percorso_oca;
	return partita_corrente;
}
int leggere_codice_partita (struct partita partita_corrente) {
	int codice_partita;
	codice_partita = partita_corrente.codice_partita;
	return codice_partita;
}
struct partita scrivere_codice_partita (struct partita partita_corrente, int codice_partita) {
	partita_corrente.codice_partita = codice_partita;
	return partita_corrente;
}
void leggere_nome_partita (struct partita partita_corrente, char nome_partita[]) {
	strcpy(nome_partita,partita_corrente.nome_partita);
}
struct partita scrivere_nome_partita (struct partita partita_corrente, char nome_partita[]) {
	strcpy(partita_corrente.nome_partita,nome_partita);
	return partita_corrente;
}

//GESTIRE GIOCATORI FUNZIONI
char leggere_carattere_pedina (struct giocatore giocatore_corrente) {
	char carattere_pedina;
	carattere_pedina = giocatore_corrente.carattere_pedina;
	return carattere_pedina;
}
struct giocatore scrivere_carattere_pedina (struct giocatore giocatore_corrente, char carattere_pedina) {
	giocatore_corrente.carattere_pedina = carattere_pedina;
	return giocatore_corrente;
}
void leggere_nome_giocatore (struct giocatore giocatore_corrente, char nome_giocatore[]) {
	strcpy (nome_giocatore, giocatore_corrente.nome_giocatore);
}
struct giocatore scrivere_nome_giocatore (struct giocatore giocatore_corrente, char nome_giocatore[]) {
	strcpy (giocatore_corrente.nome_giocatore, nome_giocatore);
	return giocatore_corrente;
}
int leggere_numero_lanci_dadi (struct giocatore giocatore_corrente) {
	int numero_lanci;
	numero_lanci = giocatore_corrente.numero_lanci;
	return numero_lanci;
}
struct giocatore scrivere_numero_lanci_dadi (struct giocatore giocatore_corrente, int numero_lanci) {
	giocatore_corrente.numero_lanci = numero_lanci;
	return giocatore_corrente;
}
int leggere_posizione_casella (struct giocatore giocatore_corrente) {
	int posizione_casella;
	posizione_casella = giocatore_corrente.posizione_casella;
	return posizione_casella;
}
struct giocatore scrivere_posizione_casella (struct giocatore giocatore_corrente, int posizione_casella) {
	giocatore_corrente.posizione_casella = posizione_casella;
	return giocatore_corrente;
}
int leggere_stato (struct giocatore giocatore_corrente) {
	int stato_corrente;
	stato_corrente = giocatore_corrente.stato;
	return stato_corrente;
}
struct giocatore scrivere_stato (struct giocatore giocatore_corrente, int stato_corrente) {
	giocatore_corrente.stato = stato_corrente;
	return giocatore_corrente;
}
int leggere_numero_turni_blocco (struct giocatore giocatore_corrente) {
	int numero_turni;
	numero_turni = giocatore_corrente.numero_turni_blocco;
	return numero_turni;
}
struct giocatore scrivere_numero_turni_blocco (struct giocatore giocatore_corrente, int numero_turni) {
	giocatore_corrente.numero_turni_blocco = numero_turni;
	return giocatore_corrente;
}
int leggere_dado_giocatore (struct giocatore giocatore_corrente, int posizione) {
	int dado;
	dado = giocatore_corrente.dadi[posizione];
	return dado;
}
struct giocatore scrivere_dado_giocatore (struct giocatore giocatore_corrente, int dado, int posizione) {
	giocatore_corrente.dadi[posizione] = dado;
	return giocatore_corrente;
}

//GESTIRE PERCORSO FUNZIONI
int leggere_casella (struct percorso percorso_oca, int pos) {
	int casella;
	casella = percorso_oca.caselle[pos];
	return casella;
}
struct percorso scrivere_casella (struct percorso percorso_oca, int pos, int casella) {
	percorso_oca.caselle[pos] = casella;
	return percorso_oca;
}
int leggere_dimensione (struct percorso percorso_oca) {
	int dimensione;
	dimensione = percorso_oca.dimensione;
	return dimensione;
}
struct percorso scrivere_dimensione (struct percorso percorso_oca, int nuova_dimensione) {
	percorso_oca.dimensione = nuova_dimensione;
	return percorso_oca;
}
struct percorso svuotare_percorso (struct percorso percorso_oca) {
	int i;
	i=0;
	while (i <= leggere_dimensione (percorso_oca)) {
		percorso_oca = scrivere_casella (percorso_oca, i, CASELLA_VUOTA);
		i++;
	}
	return percorso_oca;
}
struct percorso calcolare_percorso (struct percorso percorso_oca) {
	int i, posizione_x;
	posizione_x = OCA;
	i = posizione_x;
	while (i <= leggere_dimensione(percorso_oca)) {
		percorso_oca = scrivere_casella (percorso_oca, i, COD_OCA);
		i = i + posizione_x;
	}
	posizione_x = calcolare_posizione (PONTE, LUNGHEZZA_MAX, leggere_dimensione (percorso_oca));
	percorso_oca = controllare_posizione_oca (percorso_oca, posizione_x, COD_PONTE);
	posizione_x = calcolare_posizione (LOCANDA, LUNGHEZZA_MAX, leggere_dimensione (percorso_oca));
	percorso_oca = controllare_posizione_oca (percorso_oca, posizione_x, COD_LOCANDA);
	posizione_x = calcolare_posizione (POZZO, LUNGHEZZA_MAX, leggere_dimensione (percorso_oca));
	percorso_oca = controllare_posizione_oca (percorso_oca, posizione_x, COD_POZZO);
	posizione_x = calcolare_posizione (LABIRINTO, LUNGHEZZA_MAX, leggere_dimensione (percorso_oca));
	percorso_oca = controllare_posizione_oca (percorso_oca, posizione_x, COD_LABIRINTO);
	posizione_x = calcolare_posizione (PRIGIONE, LUNGHEZZA_MAX, leggere_dimensione (percorso_oca));
	percorso_oca = controllare_posizione_oca (percorso_oca, posizione_x, COD_PRIGIONE);
	posizione_x = calcolare_posizione (SCHELETRO, LUNGHEZZA_MAX, leggere_dimensione (percorso_oca));
	percorso_oca = controllare_posizione_oca (percorso_oca, posizione_x, COD_SCHELETRO);
	percorso_oca = scrivere_casella (percorso_oca, leggere_dimensione (percorso_oca), COD_FINE);
	return percorso_oca;
}
int calcolare_posizione (int primo_termine, int secondo_termine, int quarto_termine) {
	int posizione_x, moltiplicazione;
	float divisione;
	moltiplicazione = primo_termine * quarto_termine;
	divisione = moltiplicazione / secondo_termine;
	posizione_x = calcolare_parte_intera (divisione);
	return posizione_x;
}
int calcolare_parte_intera (float decimale) {
	int i, intero;
	i = 1;
	#define INTERO_VUOTO 0
	intero = 0;
	while (intero == INTERO_VUOTO) {
		if (i>decimale) {
			intero = i - 1;
		}
		i++;
	}
	return intero;
}
int calcolare_pari_dispari (int numero) {
	#define DIVISORE 2
	int resto, risultato;
	resto = calcolare_resto_divisione (numero, DIVISORE);
	if (resto == PARI) {
		risultato = PARI;
	} else {
		risultato = DISPARI;
	}
	return risultato;
}
int calcolare_resto_divisione (int dividendo, int divisore) {
	int resto;
	resto = dividendo;
	while (resto >= divisore) {
		resto = resto - divisore;
	}
	return resto;
}
struct percorso controllare_posizione_oca (struct percorso percorso_oca, int pos, int codice) {
	#define CASELLA_PRECEDENTE 1
	if (leggere_casella(percorso_oca, pos) == CASELLA_VUOTA) {
			percorso_oca = scrivere_casella (percorso_oca, pos, codice);
	} else {
			percorso_oca = scrivere_casella (percorso_oca, pos - CASELLA_PRECEDENTE, codice);
	}
	return percorso_oca;
}
void stampare_percorso (struct partita partita_corrente) {
	int numero_casella, numero_righe;
	struct percorso percorso_oca;
	percorso_oca = leggere_percorso(partita_corrente);
	numero_casella = 1;
	numero_righe = 0;
	while (numero_casella <= leggere_dimensione(percorso_oca)) {
		stampare_trattini_inizio_fine (percorso_oca, numero_casella, numero_righe);
		numero_casella = gestire_caselle (partita_corrente, numero_casella, numero_righe);
		numero_righe++;
	}
	stampare_trattini_inizio_fine (percorso_oca, numero_casella, numero_righe);
	stampare_fine_riga(calcolare_numero_fine_riga_percorso (numero_righe));
}
int calcolare_numero_fine_riga_percorso (int numero_righe) {
	#define NUMERO_RIGHE_MAX 6
	#define NUMERO_RIGA 2
	int numero_fine_riga;
	numero_fine_riga = (NUMERO_RIGHE_MAX - (numero_righe)) * NUMERO_RIGA;
	return numero_fine_riga;
}
void stampare_trattini_inizio_fine (struct percorso percorso_oca, int numero_casella, int numero_righe) {
	int numero_trattini, numero_spazi;
	numero_trattini = definire_trattini_inizio_fine (percorso_oca, numero_casella, numero_righe);
	numero_spazi = definire_spazi_inizio_fine (percorso_oca, numero_casella, numero_trattini, numero_righe);
	stampare_spazi (NUMERO_SPAZI_PERCORSO, SPAZIO);
	stampare_spazi (numero_spazi, SPAZI);
	stampare_trattini_righe (numero_trattini);
}
int definire_trattini_inizio_fine (struct percorso percorso_oca, int numero_casella, int numero_righe) {
	#define CASELLA_PRECEDENTE 1
	int numero_trattini;
	if (numero_casella - CASELLA_PRECEDENTE >= leggere_dimensione (percorso_oca)) {
		numero_trattini = calcolare_numero_trattini_ultima_riga (numero_casella);
	} else {
		numero_trattini = calcolare_numero_trattini_righe (numero_righe);
	}
	return numero_trattini;
}
int definire_spazi_inizio_fine (struct percorso percorso_oca, int numero_casella, int numero_trattini, int numero_righe) {
	int numero_spazi;
	if (numero_casella - CASELLA_PRECEDENTE >= leggere_dimensione(percorso_oca)) {
 		numero_spazi = calcolare_numero_spazi_ultima_riga (numero_trattini, numero_righe);
	} else {
		numero_spazi = calcolare_numero_spazi_righe (numero_righe);
	}
	return numero_spazi;
}
int calcolare_numero_trattini_ultima_riga (int numero_casella) {
	int numero_trattini;
	numero_trattini = numero_casella;
	numero_trattini--;
	while (numero_trattini > NUMERO_COLONNE) {
		numero_trattini = numero_trattini - NUMERO_COLONNE;
	}
	return numero_trattini;
}
int calcolare_numero_spazi_ultima_riga (int numero_trattini, int numero_righe) {
	#define SPAZIO_NULLO 0
	int numero_spazi;
	numero_spazi = SPAZIO_NULLO;
	if (calcolare_pari_dispari (numero_righe) == PARI) {
		numero_spazi = NUMERO_COLONNE - numero_trattini;
	}
	return numero_spazi;
}
int calcolare_numero_trattini_righe (int numero_righe) {
	int numero_trattini;
	#define PRIMA_RIGA 0
	numero_trattini = NUMERO_COLONNE;
	if (numero_righe != PRIMA_RIGA) {
		numero_trattini = numero_trattini - 1;
	}
	return numero_trattini;
}
int calcolare_numero_spazi_righe (int numero_righe) {
	#define PRIMA_RIGA 0
	#define SPAZIO_SINGOLO 1
	#define SPAZIO_NULLO 0
	int numero_spazi;
	numero_spazi = SPAZIO_NULLO;
	if (numero_righe != PRIMA_RIGA) {
		if (calcolare_pari_dispari (numero_righe) == PARI) {
			numero_spazi = SPAZIO_SINGOLO;
		}
	}
	return numero_spazi;
}
void stampare_trattini_righe (int numero_trattini) {
	int i;
	i = 1;
	while (i <= numero_trattini) {
		stampare_stringa_caratteri (TRATTINI);
		i++;
	}
	stampare_carattere (TRATTINO);
	stampare_carattere (FINE_RIGA);
}

int gestire_caselle (struct partita partita_corrente, int numero_casella, int numero_righe) {
	int casella_stampare, numero_spazi, numero_c;
	struct percorso percorso_oca;
	percorso_oca = leggere_percorso (partita_corrente);
	casella_stampare = calcolare_stampa_sx_dx (percorso_oca, numero_casella, numero_righe);
	numero_spazi = calcolare_numero_spazi_celle_ultima_riga (percorso_oca, numero_casella, numero_righe);
	stampare_spazi (NUMERO_SPAZI_PERCORSO, SPAZIO);
	stampare_spazi (numero_spazi, SPAZI);
	numero_c = numero_casella;
	numero_c = gestire_stampa_caselle_riga (partita_corrente, numero_c, casella_stampare, numero_righe);
	return numero_c;
}
int gestire_stampa_caselle_riga (struct partita partita_corrente, int numero_casella, int casella_stampare, int numero_righe) {
	int contatore_colonne, tipo_casella, numero_c;
	contatore_colonne = 1;
	struct percorso percorso_oca;
	percorso_oca = leggere_percorso (partita_corrente);
	numero_c = numero_casella;
	while ((contatore_colonne <= NUMERO_COLONNE) && (numero_c <= leggere_dimensione (percorso_oca))) {
		tipo_casella = definire_tipo_casella (partita_corrente,casella_stampare);
		casella_stampare = gestire_tipo_casella (partita_corrente,casella_stampare, tipo_casella, numero_righe);
		contatore_colonne++;
		numero_c++;
	}
	stampare_carattere (TRATTINO_VERTICALE);
	stampare_carattere (FINE_RIGA);
	return numero_c;
}
int calcolare_stampa_sx_dx (struct percorso percorso_oca, int numero_casella, int numero_righe) {
	int numero_caselle_mancanti, casella_stampare;
	numero_caselle_mancanti = leggere_dimensione (percorso_oca) - numero_casella;
	if (calcolare_pari_dispari (numero_righe) != PARI) {
		if (numero_caselle_mancanti >= NUMERO_COLONNE) {
			casella_stampare = numero_casella + NUMERO_COLONNE - 1;
		} else {
			casella_stampare = numero_casella + numero_caselle_mancanti;
		}
	} else {
		casella_stampare = numero_casella;
	}
	return casella_stampare;
}
int calcolare_numero_spazi_celle_ultima_riga (struct percorso percorso_oca, int numero_casella, int numero_righe) {
	#define SPAZIO_NULLO 0
	int numero_caselle_mancanti, numero_spazi;
	numero_caselle_mancanti = leggere_dimensione (percorso_oca) - numero_casella;
	numero_spazi = SPAZIO_NULLO;
	if (calcolare_pari_dispari(numero_righe) != PARI) {
		if (numero_caselle_mancanti < NUMERO_COLONNE) {
			numero_spazi = (NUMERO_COLONNE - numero_caselle_mancanti) - 1;
		}
	}
	return numero_spazi;
}
int definire_tipo_casella (struct partita partita_corrente, int casella_stampare) {
	struct percorso percorso_oca;
	percorso_oca = leggere_percorso(partita_corrente);
	int tipo_casella;
	#define CASSELLA_NORMALE 0
	#define CASSELLA_SPECIALE 1
	#define CASSELLA_GIOCATORE 2
	if (controllare_numero_giocatori (partita_corrente, casella_stampare) == CASELLA_VUOTA) {
		if (leggere_casella (percorso_oca, casella_stampare) != CASELLA_VUOTA) {
			tipo_casella = CASSELLA_SPECIALE;
		} else {
			tipo_casella = CASSELLA_NORMALE;
		}
	}else{
		tipo_casella = CASSELLA_GIOCATORE;
	}
	return tipo_casella;
}
int gestire_tipo_casella (struct partita partita_corrente, int casella_stampare, int tipo_casella, int numero_righe) {
	int casella_s;
	#define CASSELLA_NORMALE 0
	#define CASSELLA_SPECIALE 1
	#define CASSELLA_GIOCATORE 2
	if (tipo_casella == CASSELLA_SPECIALE) {
		stampare_casella_speciale (casella_stampare);
	} else if (tipo_casella == CASSELLA_NORMALE) {
		stampare_casella (casella_stampare);
	} else if (tipo_casella == CASSELLA_GIOCATORE){
		stampare_pedine_giocatori (partita_corrente, casella_stampare);
	}
	casella_s = aggiornare_casella_stampare (casella_stampare, numero_righe);
	return casella_s;
}
int aggiornare_casella_stampare (int casella_stampare, int numero_righe) {
	int casella_s;
	casella_s = casella_stampare;
	if (calcolare_pari_dispari (numero_righe) != PARI) {
		casella_s--;
	} else {
		casella_s++;
	}
	return casella_s;
}
int controllare_numero_giocatori (struct partita partita_corrente, int casella_stampare) {
	struct giocatore giocatore_corrente;
	int i,numero_giocatori;
	numero_giocatori = CASELLA_VUOTA;
	i = 1;
	while (i <= leggere_numero_giocatori (partita_corrente) && numero_giocatori == CASELLA_VUOTA) {
		giocatore_corrente = leggere_giocatore (partita_corrente,i);
		if (casella_stampare == leggere_posizione_casella (giocatore_corrente)) {
			numero_giocatori = numero_giocatori + 1;
		}
		i++;
	}
	return numero_giocatori;
}
void stampare_casella_speciale (int casella_stampare) {
	stampare_carattere (TRATTINO_VERTICALE);
	stampare_stringa_caratteri (SPAZIO);
	printf (COLORE_GRASSETTO_BLU"%2d"COLORE_SPENTO_BLU, casella_stampare);
	stampare_stringa_caratteri (SPAZIO);
}
void stampare_casella (int casella_stampare) {
	stampare_carattere (TRATTINO_VERTICALE);
	stampare_stringa_caratteri (SPAZIO);
	printf ("%2d", casella_stampare);
	stampare_stringa_caratteri (SPAZIO);
}
void stampare_pedine_giocatori (struct partita partita_corrente, int casella_stampare) {
	#define NUMERO_MAX_GIOCATORI 4
	int i;
	i = 1;
	struct giocatore giocatore_corrente;
	stampare_carattere (TRATTINO_VERTICALE);
	while (i <= NUMERO_MAX_GIOCATORI) {
		giocatore_corrente = leggere_giocatore (partita_corrente, i);
		if ((casella_stampare == leggere_posizione_casella (giocatore_corrente)) && (i <= leggere_numero_giocatori (partita_corrente))) {
			stampare_carattere_rosso(leggere_carattere_pedina (giocatore_corrente));
		} else {
			stampare_stringa_caratteri (SPAZIO);
		}
		i++;
	}
}
void stampare_fine_riga (int numero_fine_riga) {
	int i;
	i = 1;
	while (i <= numero_fine_riga) {
		stampare_carattere (FINE_RIGA);
		i++;
	}
}
void stampare_spazi (int numero_spazi, const char spazi[]) {
	int i;
	i = 1;
	while (i <= numero_spazi) {
		stampare_stringa_caratteri (spazi);
		i++;
	}
}
