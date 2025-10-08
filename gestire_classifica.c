#include "gestire_classifica.h"
#include "giocare_partita.h"
#include "gestire_costanti.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
const char *FILE_CLASSIFICA = "file_classifica.bin";
#define STATO_PARTITA 0
#define STATO_FINE_ESCI 3
//GESTIRE GIOCATORI PROTOTIPI
void leggere_nome_giocatore_classificato (struct giocatore_classificato giocatore_corrente, char nome_giocatore[]);
struct giocatore_classificato scrivere_nome_giocatore_classificato (struct giocatore_classificato giocatore_corrente, char nome_giocatore[]);
int leggere_numero_lanci_classificato (struct giocatore_classificato giocatore_corrente);
struct giocatore_classificato scrivere_numero_lanci_classificato (struct giocatore_classificato giocatore_corrente, int numero_lanci);

//GESTIRE CLASSIFICA PROTOTIPI
struct giocatore_classificato leggere_giocatore_classificato (struct classifica classifica_corrente, int posizione);
struct classifica scrivere_giocatore_classificato (struct classifica classifica_corrente, struct giocatore_classificato giocatore_corrente, int posizione);
int leggere_numero_giocatori_classificato (struct classifica classifica_corrente);
struct classifica scrivere_numero_giocatori_classificato (struct classifica classifica_corrente, int numero_giocatori);

//FILE CLASSIFICA PROTOTIPI
struct classifica leggere_file_classifica (const char nome_file[]);
void scrivere_file_classifica (const char nome_file[], struct classifica classifica_corrente);

//STAMPA CLASSIFICA PROTOTIPO
void stampare_giocatori_classifica (struct classifica classifica_corrente, const char nome_file[]);
void stampare_giocatore_classifica (struct giocatore_classificato giocatore_corrente, int posizione);
void stampare_posizione_giocatore (int posizione);
void stampare_numero_lanci_giocatore (struct giocatore_classificato giocatore_corrente);
void stampare_nome_giocatore_classificato (struct giocatore_classificato giocatore_corrente);

//CLASSIFICA PROTOTIPI
struct classifica controllare_classifica_vuota (struct classifica classifica_corrente);
struct classifica aggiornare_classifica (struct classifica classifica_corrente, struct giocatore_classificato giocatore_classificato, int posizione_classificato);
struct classifica gestire_indice_classificato (struct classifica classifica_corrente, struct partita partita_corrente, int indice_giocatore);
struct classifica gestire_posizione_classificato (struct classifica classifica_corrente, struct giocatore_classificato giocatore_classificato, int risultato_controllo);
int calcolare_indice_vincitore_partita (struct partita partita_corrente);
int calcolare_condizione_classificato (struct classifica classifica_corrente, struct giocatore_classificato giocatore_classificato);
int calcolare_posizione_classificato (struct classifica classifica_corrente, struct giocatore_classificato giocatore_corrente);
struct giocatore_classificato leggere_vincitore_partita (struct partita partita_corrente, int indice_giocatore);

//MENU CLASSIFICA PROTOTIPI

//MENU CLASSIFICA FUNZIONI
void gestire_menu_classifica (const char nome_file_classifica[]) {
	stampare_classifica (FILE_CLASSIFICA);
	stampare_file (nome_file_classifica);
	verificare_esci (FINE_ESCI, FINE_ESCI);
}


//STAMPA CLASSIFICA FUNZIONI
void stampare_classifica (const char file_classifica[]) {
	struct classifica classifica_corrente;
	const char *FILE_STAMPARE_CLASSIFICA = "file_stampare_classifica.txt";
	stampare_intestazione_gioco (FILE_MESSAGGI);
	stampare_intestazione_tabella (FILE_STAMPARE_CLASSIFICA);
	classifica_corrente = leggere_file_classifica (file_classifica);
	classifica_corrente = controllare_classifica_vuota (classifica_corrente);
	stampare_giocatori_classifica (classifica_corrente, FILE_STAMPARE_CLASSIFICA);
}
void stampare_giocatori_classifica (struct classifica classifica_corrente, const char nome_file[]) {
	#define COD_SEPARATORI_FINE 1
	#define COD_SEPARATORI_RIGHE 3
	#define NUMERO_SPAZI_CLASSIFICA 20
	#define NUMERO_RIGHE_MAX_CLASSIFICA 12
	int i, numero_fine_riga;
	struct giocatore_classificato giocatore_corrente;
	stampare_carattere (FINE_RIGA);
	stampare_struttura_tabella (nome_file, COD_SEPARATORI_RIGHE);
	i = 1;
	while (i <= leggere_numero_giocatori_classificato (classifica_corrente)) {
		stampare_spazi (NUMERO_SPAZI_CLASSIFICA, SPAZIO);
		giocatore_corrente = leggere_giocatore_classificato (classifica_corrente, i);
		stampare_giocatore_classifica (giocatore_corrente, i);
		stampare_carattere (FINE_RIGA);
		i++;
	}
	stampare_struttura_tabella (nome_file, COD_SEPARATORI_FINE);
	numero_fine_riga = NUMERO_RIGHE_MAX_CLASSIFICA - leggere_numero_giocatori_classificato (classifica_corrente);
	stampare_fine_riga (numero_fine_riga);
}
void stampare_giocatore_classifica (struct giocatore_classificato giocatore_corrente,int posizione) {
	stampare_posizione_giocatore (posizione);
	stampare_numero_lanci_giocatore (giocatore_corrente);
	stampare_nome_giocatore_classificato (giocatore_corrente);
}
void stampare_posizione_giocatore (int posizione) {
	#define NUMERO_CASELLA_POSIZIONE 9
	int numero_spazi;
	stampare_carattere (TRATTINO_VERTICALE);
	stampare_intero (posizione);
	numero_spazi = calcolare_numero_spazi (posizione, NUMERO_CASELLA_POSIZIONE);
	stampare_spazi (numero_spazi, SPAZIO);
	stampare_carattere (TRATTINO_VERTICALE);
}
void stampare_numero_lanci_giocatore (struct giocatore_classificato giocatore_corrente) {
	int numero_spazi;
	#define NUMERO_CASELLA_LANCI 12
	stampare_intero (leggere_numero_lanci_classificato(giocatore_corrente));
	numero_spazi = calcolare_numero_spazi (leggere_numero_lanci_classificato (giocatore_corrente), NUMERO_CASELLA_LANCI);
	stampare_spazi (numero_spazi, SPAZIO);
	stampare_carattere (TRATTINO_VERTICALE);
}
void stampare_nome_giocatore_classificato (struct giocatore_classificato giocatore_corrente) {
	#define NUMERO_SPAZI_NOME 14
	char nome_giocatore[6];
	leggere_nome_giocatore_classificato(giocatore_corrente, nome_giocatore);
	stampare_stringa_caratteri (nome_giocatore);
	stampare_spazi(calcolare_numero_spazi_nome (nome_giocatore, NUMERO_SPAZI_NOME), SPAZIO);
	stampare_carattere (TRATTINO_VERTICALE);
}

//FUNZIONI FILE CLASSIFICA FUNZIONI
struct classifica leggere_file_classifica (const char nome_file[]) {
	#define ELEMENTO 1
	FILE *file_classifica;
	struct classifica classifica_corrente;
	file_classifica = fopen (nome_file, "rb");
	fread (&classifica_corrente, sizeof (struct classifica),ELEMENTO , file_classifica);
	return classifica_corrente;
}
void scrivere_file_classifica (const char nome_file[], struct classifica classifica_corrente) {
	FILE *file_classifica;
	file_classifica = fopen (nome_file, "wb");
	fwrite (&classifica_corrente, sizeof (struct classifica),ELEMENTO , file_classifica);
	fclose (file_classifica);
}

//CLASSIFICA FUNZIONI
void calcolare_classifica (struct partita partita_corrente) {
	struct classifica classifica_corrente;
	int indice_giocatore;
	if(leggere_stato_partita(partita_corrente) != STATO_FINE_ESCI) {
		classifica_corrente = leggere_file_classifica (FILE_CLASSIFICA);
		classifica_corrente = controllare_classifica_vuota (classifica_corrente);
		indice_giocatore = calcolare_indice_vincitore_partita (partita_corrente);
		classifica_corrente = gestire_indice_classificato (classifica_corrente, partita_corrente, indice_giocatore);
		scrivere_file_classifica (FILE_CLASSIFICA, classifica_corrente);
	}
}
struct classifica controllare_classifica_vuota (struct classifica classifica_corrente) {
	#define NUMERO_MINIMO_GIOCATORI 1
	#define NUMERO_NULLO_GIOCATORI 0
	if ((leggere_numero_giocatori_classificato (classifica_corrente) < NUMERO_MINIMO_GIOCATORI) || (leggere_numero_giocatori_classificato (classifica_corrente) > NUMERO_CLASSIFICATI_MAX)) {
		classifica_corrente = scrivere_numero_giocatori_classificato (classifica_corrente, NUMERO_NULLO_GIOCATORI);
	}
	return classifica_corrente;
}
struct classifica gestire_indice_classificato (struct classifica classifica_corrente, struct partita partita_corrente,int indice_giocatore) {
	#define GIOCATORE_NULLO 0
	int risultato_controllo;
	struct giocatore_classificato giocatore_classificato;
	if (indice_giocatore != GIOCATORE_NULLO){
		giocatore_classificato = leggere_vincitore_partita (partita_corrente, indice_giocatore);
		risultato_controllo = calcolare_condizione_classificato (classifica_corrente, giocatore_classificato);
		classifica_corrente = gestire_posizione_classificato (classifica_corrente, giocatore_classificato, risultato_controllo);
	}
	return classifica_corrente;
}
struct classifica gestire_posizione_classificato (struct classifica classifica_corrente, struct giocatore_classificato giocatore_classificato, int risultato_controllo) {
	#define CLASSIFICATO 1
	int posizione_classificato;
	if (risultato_controllo == CLASSIFICATO) {
		posizione_classificato = calcolare_posizione_classificato (classifica_corrente, giocatore_classificato);
		classifica_corrente = aggiornare_classifica (classifica_corrente,giocatore_classificato, posizione_classificato);
	}
	return classifica_corrente;
}
struct classifica aggiornare_classifica (struct classifica classifica_corrente, struct giocatore_classificato giocatore_classificato, int posizione_classificato) {
	struct giocatore_classificato giocatore_corrente;
	int i;
	#define NUOVO_CLASSIFICATO 1
	if (leggere_numero_giocatori_classificato (classifica_corrente) < NUMERO_CLASSIFICATI_MAX) {
		i = leggere_numero_giocatori_classificato (classifica_corrente);
		classifica_corrente = scrivere_numero_giocatori_classificato (classifica_corrente, leggere_numero_giocatori_classificato (classifica_corrente) + NUOVO_CLASSIFICATO);
	} else {
		i = leggere_numero_giocatori_classificato (classifica_corrente) - NUOVO_CLASSIFICATO;
	}
	while (i >= posizione_classificato) {
		giocatore_corrente = leggere_giocatore_classificato (classifica_corrente, i);
		classifica_corrente = scrivere_giocatore_classificato (classifica_corrente, giocatore_corrente, i+1);
		i--;
	}
	classifica_corrente = scrivere_giocatore_classificato (classifica_corrente, giocatore_classificato, posizione_classificato);
	return classifica_corrente;
}
int calcolare_indice_vincitore_partita (struct partita partita_corrente) {
	struct giocatore giocatore_corrente;
	struct percorso percorso_oca;
	#define GIOCATORE_NULLO 0
	percorso_oca = leggere_percorso (partita_corrente);
	int indice_giocatore;
	int i;
	i = 1;
	indice_giocatore = GIOCATORE_NULLO;
	while ((i <= leggere_numero_giocatori (partita_corrente)) && (indice_giocatore == GIOCATORE_NULLO)) {
		giocatore_corrente = leggere_giocatore (partita_corrente, i);
		if (leggere_posizione_casella (giocatore_corrente) == leggere_dimensione (percorso_oca)) {
			indice_giocatore = i;
		}
		i++;
	}
	return indice_giocatore;
}
struct giocatore_classificato leggere_vincitore_partita (struct partita partita_corrente, int indice_giocatore) {
	struct giocatore_classificato giocatore_classificato;
	struct giocatore giocatore_corrente;
	char nome_giocatore[LUNGHEZZA_NOME];
	giocatore_corrente = leggere_giocatore (partita_corrente, indice_giocatore);
	leggere_nome_giocatore (giocatore_corrente, nome_giocatore);
	giocatore_classificato = scrivere_nome_giocatore_classificato (giocatore_classificato, nome_giocatore);
	giocatore_classificato = scrivere_numero_lanci_classificato (giocatore_classificato, leggere_numero_lanci_dadi (giocatore_corrente));
	return giocatore_classificato;
}
int calcolare_condizione_classificato (struct classifica classifica_corrente,struct giocatore_classificato giocatore_classificato) {
	#define CLASSIFICATO 1
	#define NO_CLASSIFICATO 0
	int risultato_controllo, i;
	struct giocatore_classificato giocatore_corrente;
	risultato_controllo = NO_CLASSIFICATO;
	if (leggere_numero_giocatori_classificato (classifica_corrente) <= NUMERO_CLASSIFICATI_MAX) {
		risultato_controllo = CLASSIFICATO;
	} else {
		i = 1;
		while ((i <= leggere_numero_giocatori_classificato (classifica_corrente)) && (risultato_controllo == NO_CLASSIFICATO)){
			giocatore_corrente = leggere_giocatore_classificato (classifica_corrente, i);
			if (leggere_numero_lanci_classificato (giocatore_corrente) > leggere_numero_lanci_classificato (giocatore_classificato)) {
				risultato_controllo = CLASSIFICATO;
			}
			i++;
		}
	}
	return risultato_controllo;
}
int calcolare_posizione_classificato (struct classifica classifica_corrente, struct giocatore_classificato giocatore_classificato) {
	#define POSIZIONE_NULLA 1
	int i;
	i = 1;
	int posizione_classificato;
	posizione_classificato = POSIZIONE_NULLA;
	struct giocatore_classificato giocatore_corrente;
	while ((i <= leggere_numero_giocatori_classificato (classifica_corrente)) && (posizione_classificato == POSIZIONE_NULLA)) {
		giocatore_corrente = leggere_giocatore_classificato (classifica_corrente, i);
		if (leggere_numero_lanci_classificato (giocatore_corrente) > leggere_numero_lanci_classificato (giocatore_classificato)) {
			posizione_classificato = i;
		} else if ((i == leggere_numero_giocatori_classificato (classifica_corrente)) && (leggere_numero_lanci_classificato (giocatore_classificato) > leggere_numero_lanci_classificato(giocatore_corrente))) {
			posizione_classificato = i + 1;
		}
		i++;
	}
	return posizione_classificato;
}

//GESTIRE GIOCATORI FUNZIONI
void leggere_nome_giocatore_classificato (struct giocatore_classificato giocatore_corrente,char nome_giocatore[]) {
	strcpy (nome_giocatore, giocatore_corrente.nome_giocatore);
}
struct giocatore_classificato scrivere_nome_giocatore_classificato (struct giocatore_classificato giocatore_corrente, char nome_giocatore[]) {
	strcpy (giocatore_corrente.nome_giocatore, nome_giocatore);
	return giocatore_corrente;
}
int leggere_numero_lanci_classificato(struct giocatore_classificato giocatore_corrente){
	int numero_lanci;
	numero_lanci = giocatore_corrente.numero_lanci;
	return numero_lanci;
}
struct giocatore_classificato scrivere_numero_lanci_classificato(struct giocatore_classificato giocatore_corrente, int numero_lanci) {
	giocatore_corrente.numero_lanci = numero_lanci;
	return giocatore_corrente;
}

//GESTIRE CLASSIFICA FUNZIONI
struct giocatore_classificato leggere_giocatore_classificato(struct classifica classifica_corrente, int posizione) {
	struct giocatore_classificato giocatore_corrente;
	giocatore_corrente = classifica_corrente.elenco_giocatori[posizione];
	return giocatore_corrente;
}
struct classifica scrivere_giocatore_classificato(struct classifica classifica_corrente, struct giocatore_classificato giocatore_corrente, int posizione) {
	classifica_corrente.elenco_giocatori[posizione] = giocatore_corrente;
	return classifica_corrente;
}
int leggere_numero_giocatori_classificato(struct classifica classifica_corrente) {
	int numero_giocatori;
	numero_giocatori = classifica_corrente.numero_giocatori;
	return numero_giocatori;
}
struct classifica scrivere_numero_giocatori_classificato(struct classifica classifica_corrente, int numero_giocatori) {
	classifica_corrente.numero_giocatori = numero_giocatori;
	return classifica_corrente;
}
