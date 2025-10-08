#ifndef giocare_partita_h
#define giocare_partita_h
#define NUMERO_DADI 2
#define NUMERO_CARATTERI 6
#define NUMERO_CASELLE 91
#define NUMERO_GIOCATORI 6
struct giocatore{
	char carattere_pedina;
	char nome_giocatore[NUMERO_CARATTERI];
	int numero_lanci;
	int posizione_casella;
	int stato; //0 non bloccato //1 locanda // 2 pozzo prigione
	int numero_turni_blocco;
	int dadi[NUMERO_DADI];
};
struct percorso {
	int caselle[NUMERO_CASELLE];
	int dimensione;
};
struct partita{
	struct giocatore giocatori[NUMERO_GIOCATORI];
	int numero_giocatori;
	int turno_giocatore;
	int stato_partita; //0 non bloccato //1 salvataggio // 2 abbandono // 3 esci
	struct percorso percorso_oca;
	int codice_partita;
	char nome_partita[NUMERO_CARATTERI];
};
struct partita effettuare_operazioni_gioco (struct partita partita_letta);
struct partita gestire_menu_nuova_partita (const char nome_file_nuova_partita[]);
void stampare_file (const char nome_file[]);
struct partita effettuare_operazioni_gioco_finito (struct partita partita_letta);

void stampare_intestazione_gioco (const char nome_file[]);

void leggere_riga_file (char stringa_letta[], const char nome_file[], int posizione);

struct giocatore leggere_giocatore (struct partita partita_corrente, int posizione);
int leggere_numero_giocatori (struct partita partita_corrente);
int leggere_turno_giocatore (struct partita partita_corrente);
int leggere_stato_partita (struct partita partita_corrente);
struct partita scrivere_stato_partita (struct partita partita_corrente,int stato_partita);
struct percorso leggere_percorso (struct partita partita_corrente);
struct turno_precedente leggere_turno_precedente (struct partita partita_corrente);
int leggere_codice_partita (struct partita partita_corrente);
struct partita scrivere_codice_partita (struct partita partita_corrente, int codice_partita);
void leggere_nome_partita (struct partita partita_corrente,char nome_partita[]);

int calcolare_vittoria (struct partita partita_letta);

char leggere_carattere_pedina (struct giocatore giocatore_corrente);
void leggere_nome_giocatore (struct giocatore giocatore_corrente, char nome_giocatore[]);
struct giocatore scrivere_nome_giocatore (struct giocatore giocatore_corrente, char nome_giocatore[]);
int leggere_numero_lanci_dadi (struct giocatore giocatore_corrente);
struct giocatore scrivere_numero_lanci_dadi (struct giocatore giocatore_corrente, int numero_lanci);
int leggere_posizione_casella(struct giocatore giocatore_corrente);
struct giocatore scrivere_posizione_casella(struct giocatore giocatore_corrente, int posizione_casella);
int leggere_stato (struct giocatore giocatore_corrente);
int leggere_numero_turni_blocco (struct giocatore giocatore_corrente);

int leggere_dimensione (struct percorso percorso_oca);

int leggere_dimensione_stringa (char stringa_caratteri[]);
void stampare_intestazione_tabella (const char nome_file[]);
void stampare_struttura_tabella (const char nome_file[], int cod_stampa);
int calcolare_numero_cifre (int numero);
int calcolare_numero_spazi (int numero, int totale_caselle);
void stampare_messaggio (const char nome_file[], int cod_stampa);
void stampare_messaggio_evidenziato (const char nome_file[], int cod_stampa);
void stampare_spazi (int numero_spazi, const char spazi[]);
void stampare_fine_riga (int numero_fine_riga);
int calcolare_numero_spazi_nome (char nome_giocatore[], int totale_caselle);
int controllare_scelta_intero (int prima_scelta, int ultima_scelta);
void verificare_esci (int prima_scelta, int ultima_scelta);
void stampare_stringa_caratteri (const char stringa_caratteri[]);
void stampare_stringa_caratteri_blu (const char stringa_caratteri[]);
void stampare_carattere (const char carattere);
void stampare_carattere_rosso (const char carattere);
void stampare_intero (int intero);

#endif
