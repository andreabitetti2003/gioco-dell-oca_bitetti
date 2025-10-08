#include "salvare_partita.h"
#include "giocare_partita.h"
#include "gestire_classifica.h"
#include "gestire_costanti.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define CONTINUA_PARTITA 1
#define NUMERO_PARTITE_MAX 5
const char *FILE_SALVATAGGI = "file_salvataggi.bin";
const char *FILE_STAMPARE_SALVATAGGI = "file_stampare_salvataggi.txt";
#define STATO_FINE_ESCI 3
#define NUMERO_PARTITE 6

struct partite_salvataggio{
	struct partita partita_corrente[NUMERO_PARTITE];
	int numero_partite;
};

//FUNZIONI PARTITE PROTITIPI
struct partita leggere_partita_salvataggio (struct partite_salvataggio partite_salvate, int posizione);
struct partite_salvataggio scrivere_partita_salvataggio (struct partite_salvataggio partite_salvate, struct partita partita_corrente, int posizione);
int leggere_numero_partite_salvataggio (struct partite_salvataggio partite_salvate);
struct partite_salvataggio scrivere_numero_partite_salvataggio (struct partite_salvataggio partite_salvate, int numero_partite);

//SALVATAGGI PROTOTIPI
struct partite_salvataggio controllare_partite_salvate_vuote (struct partite_salvataggio partite_salvate);
int gestire_codice_partita (struct partite_salvataggio partite_salvate, struct partita partita_corrente);
int gestire_codice_partita_primo_salvataggio (struct partite_salvataggio partite_salvate, struct partita partita_corrente);
struct partite_salvataggio gestire_posizione_salvataggio (struct partite_salvataggio partite_salvate, struct partita partita_corrente);
struct partite_salvataggio aggiornare_posizioni_partita_primo_salvataggio (struct partite_salvataggio partite_salvate, struct partita partita_corrente);
struct partite_salvataggio aggiornare_posizioni_partite_salvataggio (struct partite_salvataggio partite_salvate, struct partita partita_salvare);

//FILE SALVATAGGI PROTOTIPI
void scrivere_file_salvataggio (const char nome_file[], struct partite_salvataggio partite_salvate);
struct partite_salvataggio leggere_file_salvataggio (const char nome_file[]);
int calcolare_numero_partite_salvataggio (const char nome_file[]);

//STAMPARE SALVATAGGI PROTOTIPI
void stampare_partite_salvataggi (const char file_salvataggi[], const char file_stampa_salvataggi[]);
void stampare_partita_salvataggi (struct partita partita_corrente, int posizione);
void stampare_indice_parita_salvataggi (int posizione);
void stampare_nome_partita_salvataggi (struct partita partita_corrente);
void stampare_dimensione_percorso_partita_salvataggi (struct partita partita_corrente);
void stampare_giocatori_partita_salvataggi (struct partita partita_corrente);

void stampare_giocatori_nulli_partita_salvataggi (struct partita partita_corrente);
struct giocatore definire_giocatore_nullo_salvataggi (struct giocatore giocatore_nullo);
int calcolare_giocatori_nulli_salvataggi (struct partita partita_corrente);
void stampare_giocatore_partita_salvataggi (struct giocatore giocatore_corrente);
void stampare_nome_giocatore_partita_salvataggi (struct giocatore giocatore_corrente);

//MENU CARICA PARTITA PROTOTIPI
struct partita controllare_menu_carica_partita (int scelta_utente);
struct partita caricare_partita (int scelta_utente);

//MENU SALVATAGGI PROTOTIPI
struct partita controllare_menu_salvataggi (struct partita partita_letta, int scelta_utente);

//MENU CARICA PARTITA FUNZIONI
struct partita gestire_menu_carica_partita (const char nome_file_carica_partita[]) {
	int scelta_utente, numero_partite_salvate;
	struct partita partita_letta;
	stampare_salvataggi (FILE_SALVATAGGI, FILE_STAMPARE_SALVATAGGI);
	stampare_file (nome_file_carica_partita);
	numero_partite_salvate = calcolare_numero_partite_salvataggio (FILE_SALVATAGGI);
	scelta_utente = controllare_scelta_intero (FINE_ESCI, numero_partite_salvate);
	partita_letta = controllare_menu_carica_partita (scelta_utente);
	return partita_letta;
}
struct partita controllare_menu_carica_partita(int scelta_utente) {
	struct partita partita_letta;
	if (scelta_utente != FINE_ESCI) {
		partita_letta = caricare_partita (scelta_utente);
	} else {
		partita_letta = scrivere_stato_partita (partita_letta, STATO_FINE_ESCI);
	}
	return partita_letta;
}
struct partita caricare_partita (int scelta_utente) {
	#define STATO_SBLOCCATO 0
	struct partite_salvataggio partite_salvate;
	struct partita partita_letta;
	partite_salvate = leggere_file_salvataggio(FILE_SALVATAGGI);
	partita_letta = leggere_partita_salvataggio(partite_salvate,scelta_utente);
	partita_letta = scrivere_stato_partita(partita_letta,STATO_SBLOCCATO);
	return partita_letta;
}
struct partita controllare_partita_vinta (struct partita partita_letta) {
	#define PARTITA 0
	if (leggere_stato_partita(partita_letta) != STATO_FINE_ESCI) {
		if (calcolare_vittoria(partita_letta) == PARTITA){
			partita_letta = effettuare_operazioni_gioco(partita_letta);
		} else {
			partita_letta = effettuare_operazioni_gioco_finito(partita_letta);
		}
	}
	return partita_letta;
}

//FILE SALVATAGGI FUNZIONI
struct partite_salvataggio leggere_file_salvataggio (const char nome_file[]) {
	#define ELEMENTO 1
	FILE *file_salvataggio;
	struct partite_salvataggio partite_salvate;
	file_salvataggio = fopen (nome_file, "rb");
	fread (&partite_salvate, sizeof (struct partite_salvataggio), ELEMENTO, file_salvataggio);
	return partite_salvate;
}
void scrivere_file_salvataggio (const char nome_file[], struct partite_salvataggio partite_salvate) {
	#define ELEMENTO 1
	FILE *file_salvataggio;
	file_salvataggio = fopen (nome_file, "wb");
	fwrite (&partite_salvate, sizeof(struct partite_salvataggio), ELEMENTO, file_salvataggio);
	fclose (file_salvataggio);
}
int calcolare_numero_partite_salvataggio (const char nome_file[]) {
	int numero_partite_salvate;
	struct partite_salvataggio partite_salvate;
	partite_salvate = leggere_file_salvataggio (nome_file);
	numero_partite_salvate = leggere_numero_partite_salvataggio (partite_salvate);
	return numero_partite_salvate;
}

//STAMPARE SALVATAGGI FUNZIONI
void stampare_salvataggi (const char file_salvataggi[], const char file_stampa_salvataggi[]) {
	stampare_intestazione_gioco (FILE_MESSAGGI);
	stampare_intestazione_tabella (file_stampa_salvataggi);
	stampare_partite_salvataggi (file_salvataggi, file_stampa_salvataggi);
}
void stampare_partite_salvataggi (const char file_salvataggi[], const char file_stampa_salvataggi[]) {
	#define COD_SEPARATORI_FINE 1
	#define NUMERO_SPAZI_SALVATAGGI 4
	#define NUMERO_RIGHE_MAX_SALVATAGGI 13
	int i, numero_fine_riga;
	struct partite_salvataggio partite_salvate;
	struct partita partita_corrente;
	i = 1;
	partite_salvate = leggere_file_salvataggio (file_salvataggi);
	partite_salvate = controllare_partite_salvate_vuote (partite_salvate);
	while (i <= leggere_numero_partite_salvataggio (partite_salvate)) {
		stampare_carattere (FINE_RIGA);
		stampare_spazi (NUMERO_SPAZI_SALVATAGGI,SPAZIO);
		partita_corrente = leggere_partita_salvataggio (partite_salvate,i);
		stampare_partita_salvataggi (partita_corrente, i);
		i++;
	}
	stampare_carattere (FINE_RIGA);
	stampare_struttura_tabella (file_stampa_salvataggi, COD_SEPARATORI_FINE);
	numero_fine_riga = NUMERO_RIGHE_MAX_SALVATAGGI - leggere_numero_partite_salvataggio (partite_salvate);
	stampare_fine_riga (numero_fine_riga);
}
void stampare_partita_salvataggi (struct partita partita_corrente, int posizione) {
	stampare_indice_parita_salvataggi (posizione);
	stampare_nome_partita_salvataggi (partita_corrente);
	stampare_dimensione_percorso_partita_salvataggi (partita_corrente);
	stampare_giocatori_partita_salvataggi (partita_corrente);
	stampare_giocatori_nulli_partita_salvataggi (partita_corrente);
	stampare_stringa_caratteri (SPAZIO);
	stampare_carattere (TRATTINO_VERTICALE);
}
void stampare_indice_parita_salvataggi (int posizione) {
	stampare_carattere (TRATTINO_VERTICALE);
	stampare_intero (posizione);
	stampare_stringa_caratteri (SPAZIO);
	stampare_carattere (TRATTINO_VERTICALE);
}
void stampare_nome_partita_salvataggi (struct partita partita_corrente) {
	#define NUMERO_SPAZI_NOME_SALVATAGGI 5
	int numero_spazi;
	char nome_partita[6];
	leggere_nome_partita (partita_corrente, nome_partita);
	stampare_stringa_caratteri (nome_partita);
	numero_spazi = calcolare_numero_spazi_nome (nome_partita, NUMERO_SPAZI_NOME_SALVATAGGI);
	stampare_spazi (numero_spazi, SPAZIO);
	stampare_carattere (TRATTINO_VERTICALE);
}
void stampare_dimensione_percorso_partita_salvataggi (struct partita partita_corrente) {
	#define NUMERO_SPAZI_PERCORSO 6
	struct percorso percorso_oca;
	percorso_oca = leggere_percorso (partita_corrente);
	stampare_stringa_caratteri (SPAZIO);
	stampare_carattere (TRATTINO_VERTICALE);
	stampare_intero(leggere_dimensione (percorso_oca));
	stampare_spazi (NUMERO_SPAZI_PERCORSO, SPAZIO);
	stampare_carattere (TRATTINO_VERTICALE);
}
void stampare_giocatori_partita_salvataggi (struct partita partita_corrente) {
	struct giocatore giocatore_corrente;
	int i;
	i = 1;
	while (i <= leggere_numero_giocatori (partita_corrente)) {
		giocatore_corrente = leggere_giocatore (partita_corrente, i);
		stampare_giocatore_partita_salvataggi (giocatore_corrente);
		i++;
	}
}
void stampare_giocatori_nulli_partita_salvataggi (struct partita partita_corrente) {
	int numero_giocatori_nulli, i;
	struct giocatore giocatore_nullo;
	numero_giocatori_nulli = calcolare_giocatori_nulli_salvataggi (partita_corrente);
	giocatore_nullo = definire_giocatore_nullo_salvataggi (giocatore_nullo);
	i = 1;
	while (i <= numero_giocatori_nulli) {
		stampare_giocatore_partita_salvataggi (giocatore_nullo);
		i++;
	}
}
struct giocatore definire_giocatore_nullo_salvataggi (struct giocatore giocatore_nullo) {
	char nome_giocatore[6];
	#define PRIMA_POSIZIONE 0
	nome_giocatore[PRIMA_POSIZIONE] = ' ';
	giocatore_nullo = scrivere_nome_giocatore (giocatore_nullo, nome_giocatore);
	return giocatore_nullo;
}
int calcolare_giocatori_nulli_salvataggi (struct partita partita_corrente) {
	#define NUMERO_GIOCATORI_MAX 4
	int numero_giocatori_nulli;
	numero_giocatori_nulli = NUMERO_GIOCATORI_MAX - leggere_numero_giocatori (partita_corrente);
	return numero_giocatori_nulli;
}
void stampare_giocatore_partita_salvataggi (struct giocatore giocatore_corrente) {
	stampare_stringa_caratteri (SPAZIO);
	stampare_carattere (TRATTINO_VERTICALE);
	stampare_nome_giocatore_partita_salvataggi (giocatore_corrente);
}
void stampare_nome_giocatore_partita_salvataggi (struct giocatore giocatore_corrente) {
	char nome_giocatore[6];
	#define NUMERO_SPAZI_NOME 9
	leggere_nome_giocatore (giocatore_corrente, nome_giocatore);
	stampare_stringa_caratteri (nome_giocatore);
	stampare_spazi (calcolare_numero_spazi_nome (nome_giocatore, NUMERO_SPAZI_NOME), SPAZIO);
	stampare_carattere (TRATTINO_VERTICALE);
}

//MENU SALVATAGGI
struct partita gestire_menu_salvataggi (struct partita partita_letta, const char nome_file_nuova_partita[]) {
	int scelta_utente;
	#define STATO_SALVATAGGIO 1
	#define PARTITA 0
	if ((leggere_stato_partita (partita_letta) == STATO_SALVATAGGIO) && (calcolare_vittoria(partita_letta) == PARTITA)) {
		stampare_intestazione_gioco (FILE_MESSAGGI);
		stampare_file (nome_file_nuova_partita);
		scelta_utente = controllare_scelta_intero (FINE_ESCI, CONTINUA_PARTITA);
		partita_letta = controllare_menu_salvataggi (partita_letta, scelta_utente);
	}
	return partita_letta;
}
struct partita controllare_menu_salvataggi (struct partita partita_letta, int scelta_utente) {
	#define STATO_SBLOCCATO 0
	if (scelta_utente == CONTINUA_PARTITA) {
		partita_letta = scrivere_stato_partita (partita_letta, STATO_SBLOCCATO);
		partita_letta = effettuare_operazioni_gioco (partita_letta);
	}
	return partita_letta;
}

//SALVATAGGI FUNZIONI
struct partita aggiornare_salvataggi_file (struct partita partita_corrente) {
	#define PARTITA_SALVARE 1
	int codice_partita;
	struct partite_salvataggio partite_salvate;
	if (leggere_stato_partita (partita_corrente) == PARTITA_SALVARE) {
		partite_salvate = leggere_file_salvataggio (FILE_SALVATAGGI);
		partite_salvate = controllare_partite_salvate_vuote (partite_salvate);
		partite_salvate = gestire_posizione_salvataggio (partite_salvate, partita_corrente);
		codice_partita = gestire_codice_partita (partite_salvate, partita_corrente);
		scrivere_file_salvataggio (FILE_SALVATAGGI, partite_salvate);
		partita_corrente = scrivere_codice_partita (partita_corrente, codice_partita);
	}
	return partita_corrente;
}
struct partite_salvataggio controllare_partite_salvate_vuote (struct partite_salvataggio partite_salvate) {
	#define NUMERO_MINIMO_PARTITE 1
	#define NUMERO_NULLO_PARTITE 0
	if ((leggere_numero_partite_salvataggio(partite_salvate) < NUMERO_MINIMO_PARTITE) || (leggere_numero_partite_salvataggio(partite_salvate) > NUMERO_PARTITE_MAX)) {
		partite_salvate = scrivere_numero_partite_salvataggio(partite_salvate,NUMERO_NULLO_PARTITE);
	}
	return partite_salvate;
}
int gestire_codice_partita (struct partite_salvataggio partite_salvate, struct partita partita_corrente) {
	#define PARTITA_NO_SALVATA 0
	int codice_partita;
	if (leggere_codice_partita(partita_corrente) == PARTITA_NO_SALVATA) {
		codice_partita = gestire_codice_partita_primo_salvataggio (partite_salvate, partita_corrente);
	} else {
		codice_partita = leggere_codice_partita (partita_corrente);
	}
	return codice_partita;
}
int gestire_codice_partita_primo_salvataggio (struct partite_salvataggio partite_salvate, struct partita partita_corrente) {
	#define SALVATAGGIO_SINGOLO 1
	int codice_partita;
	if (leggere_numero_partite_salvataggio (partite_salvate) == NUMERO_PARTITE_MAX) {
		codice_partita = NUMERO_PARTITE_MAX;
	} else {
		codice_partita = leggere_numero_partite_salvataggio (partite_salvate);
	}
	return codice_partita;
}
struct partite_salvataggio gestire_posizione_salvataggio(struct partite_salvataggio partite_salvate, struct partita partita_corrente) {
	#define PARTITA_NO_SALVATA 0
	if (leggere_codice_partita(partita_corrente) == PARTITA_NO_SALVATA) {
		partite_salvate = aggiornare_posizioni_partita_primo_salvataggio(partite_salvate, partita_corrente);
	} else {
		partite_salvate = scrivere_partita_salvataggio(partite_salvate, partita_corrente, leggere_codice_partita(partita_corrente));
	}
	return partite_salvate;
}
struct partite_salvataggio aggiornare_posizioni_partita_primo_salvataggio(struct partite_salvataggio partite_salvate, struct partita partita_corrente) {
	#define SALVATAGGIO_SINGOLO 1
	if (leggere_numero_partite_salvataggio(partite_salvate) == NUMERO_PARTITE_MAX) {
		partita_corrente = scrivere_codice_partita(partita_corrente,NUMERO_PARTITE_MAX);
		partite_salvate = aggiornare_posizioni_partite_salvataggio(partite_salvate,partita_corrente);
	} else {
		partita_corrente = scrivere_codice_partita (partita_corrente, leggere_numero_partite_salvataggio(partite_salvate) + SALVATAGGIO_SINGOLO);
		partite_salvate = scrivere_partita_salvataggio (partite_salvate, partita_corrente, leggere_numero_partite_salvataggio (partite_salvate) + SALVATAGGIO_SINGOLO);
		partite_salvate = scrivere_numero_partite_salvataggio (partite_salvate,leggere_numero_partite_salvataggio(partite_salvate) + SALVATAGGIO_SINGOLO);
	}
	return partite_salvate;
}
struct partite_salvataggio aggiornare_posizioni_partite_salvataggio (struct partite_salvataggio partite_salvate, struct partita partita_salvare) {
	#define SALVATAGGIO_SINGOLO 1
	int i;
	struct partita partita_corrente;
	i = 2;
	while (i <= NUMERO_PARTITE_MAX) {
		partita_corrente = leggere_partita_salvataggio (partite_salvate, i);
		partita_corrente = scrivere_codice_partita (partita_corrente, i-SALVATAGGIO_SINGOLO);
		partite_salvate = scrivere_partita_salvataggio (partite_salvate, partita_corrente, i-SALVATAGGIO_SINGOLO);
		i++;
	}
	partite_salvate = scrivere_partita_salvataggio (partite_salvate, partita_salvare, NUMERO_PARTITE_MAX);
	return partite_salvate;
}


//FUNZIONI PARTITE FUNZIONI
struct partita leggere_partita_salvataggio (struct partite_salvataggio partite_salvate, int posizione) {
	struct partita partita_corrente;
	partita_corrente = partite_salvate.partita_corrente[posizione];
	return partita_corrente;
}
struct partite_salvataggio scrivere_partita_salvataggio (struct partite_salvataggio partite_salvate, struct partita partita_corrente, int posizione) {
	partite_salvate.partita_corrente[posizione] = partita_corrente;
	return partite_salvate;
}
int leggere_numero_partite_salvataggio (struct partite_salvataggio partite_salvate) {
	int numero_partite;
	numero_partite = partite_salvate.numero_partite;
	return numero_partite;
}
struct partite_salvataggio scrivere_numero_partite_salvataggio (struct partite_salvataggio partite_salvate, int numero_partite) {
	partite_salvate.numero_partite = numero_partite;
	return partite_salvate;
}
