#define IMM2D_IMPLEMENTATION
#define IMM2D_WIDTH 1500
#define IMM2D_HEIGHT 1050
#define IMM2D_SCALE 1
#include "immediate2d (1).h"
#include <iostream>
#include <string>
using namespace std;

string semi[4] = { "cuori", "quadri", "fiori", "picche" };
string valori[13] = { "asso", "2", "3", "4", "5", "6", "7", "8", "9", "10", "jack", "donna", "re" };
Image carte[52];
Image copertina;
Image pulsanti;
bool premutoPrima = false;

void nuovaPartita(int& seme, int& valore, int& punteggio, int& valoreAsso); //funzione per avviare una nuova partita e gestire il gioco
void caricaCarte(); //carica le 52 immagini delle carte
void caricaCopertina(); //carica l'immagine della copertina
void caricaPulsanti(); //carica l'immagine dei pulsanti
int indiceCarta(int seme, int valore); //serve a calcolare la posizione della carta all'interno del vettore carte
string disegnaContatore(int valore); //converte il punteggio in stringa
bool gestisciClick(int x, int y, Image immagine, bool& premutoPrima); //gestisce il click della copertina o dei pulsanti
int gestioneAsso(int punteggio, int valore); //controllo per il valore dell'asso in base al punteggio
void riavvio(int& seme, int& valore, int& punteggio, int& valoreAsso); //se viene premuto il pulsante viene avviata una nuova partita

void run()
{
	srand(time(NULL));

	int seme = rand() % 4;
	int valore = rand() % 13;
	int punteggio = 0;
	int valoreAsso = 0;

	nuovaPartita(seme, valore, punteggio, valoreAsso); //caricamento nuova partita
	
}

void nuovaPartita(int& seme, int& valore, int& punteggio, int& valoreAsso)
{
	bool premutoPrimaCarta = false;    //variabili per controllare se è stata cliccata la copertina o un pulsante
	bool premutoPrimaRiavvio = false;

	if (valore == 0)                      //
	{                                     //
		valoreAsso = 11;                  //
		punteggio += valoreAsso;          //
	}                                     //
	if (valore < 9)                       //    
	{                                     //  gestione punteggio per la prima carta
		punteggio += valore + 1;          //
	}                                     //
	else                                  //
	{                                     //
		punteggio += 10;                  //
	}                                     //

	caricaCopertina();                    //
	caricaCarte();                        //  caricamento di tutte le immagini
	caricaPulsanti();                     //

	DrawString(50, 50, disegnaContatore(punteggio).c_str(), "Comic Sans MS", 24, White);  //disegna punteggio //funzione c.str serve per trasformare in caratteri le stringhe
	DrawImage(IMM2D_WIDTH - 250, IMM2D_HEIGHT / 2 - 75, copertina);                       //disegna il mazzo
	DrawImage((IMM2D_WIDTH / 2) - 75, IMM2D_HEIGHT / 2, carte[indiceCarta(seme, valore)]); //disegna la carta generata
	DrawImage(50, 150, pulsanti); //disegna pulsanti

	while (true)
	{
		if (gestisciClick(50, 150, pulsanti, premutoPrimaRiavvio))  //controllo per vedere se è stato premuto il tasto riavvio
		{
			riavvio(seme, valore, punteggio, valoreAsso);          
			Wait(150);
		}

		if (punteggio <= 21) 
		{
			if (gestisciClick(IMM2D_WIDTH - 250, IMM2D_HEIGHT / 2 - 75, copertina, premutoPrimaCarta))
			{
				seme = rand() % 4;         //generazione seme della nuova carta
				valore = rand() % 13;      //generazione valore della nuova carta

				if (valore == 0)                                       //
				{                                                      //
					valoreAsso = gestioneAsso(punteggio, valore);      //  
					punteggio += valoreAsso;                           //
				}                                                      //
																	   //
				if (valore < 9 && valore !=0)                          // controllo per l'aumento del punteggio + gestione valore dell'asso
				{                                                      //
					punteggio += valore + 1;                           //
				}                                                      //
				else if(valore!=0)                                     //
				{                                                      //
					punteggio += 10;                                   // le figure e il 10 valgono 10
				}                                                      //

				DrawImage((IMM2D_WIDTH / 2) - 25, IMM2D_HEIGHT / 2, carte[indiceCarta(seme, valore)]); //disegno la nuova carta
				DrawRectangle(50, 50, 50, 50, Black); //cancello il vecchio punteggio
				DrawString(50, 50, disegnaContatore(punteggio).c_str(), "Comic Sans MS", 24, White);  //disegno il nuovo contatore
			}
			Wait(33);
		}
		else
		{
			DrawString(45, 100, "Hai perso!", "Comic Sans MS", 10, White); //se il punteggio è >21 allora hai perso!
		}
	}
}

void caricaCarte()
{

	int posizione = 0;

	for (int i = 0; i < 4; i++)      //scorro i semi
	{
		for (int j = 0; j < 13; j++) //scorro i valori
		{
			string nome = "carte/" + valori[j] + "_" + semi[i] + ".png"; //path della carta
		
			carte[posizione] = LoadImage(nome.c_str()); //carica l'immagine nella posizione del vettore

			posizione++;
		}
	}

}

void caricaCopertina()
{
	string nome = "carte/copertina.png";  //path della copertina
	copertina=LoadImage(nome.c_str());    //carico la copertina
}

void caricaPulsanti()
{
	string nome = "carte/tastoRiavvia.png";  //path del tasto riavvia
	pulsanti = LoadImage(nome.c_str());      //carico l'immagine del pulsante
}

int indiceCarta(int seme, int valore)
{
	return seme * 13 + valore; //calcola la posizione della carta nel vettore
}

string disegnaContatore(int valore)
{
	string str = "";

	str += to_string(valore); //converte il valore intero in stringa

	return str;
}

bool gestisciClick(int x, int y, Image immagine, bool& premutoPrima)
{
	bool premutoAdesso = LeftMousePressed(); //controlla se il tasto sinistro è premuto

	if (premutoAdesso == true && !premutoPrima) //controlla se il mouse è stato premuto e che nel ciclo prima non fosse cliccato
	{                                           //in modo da evitare di continuare a generare carte se si tiene premuto
		int mx = MouseX();
		int my = MouseY();

		int x1 = x;
		int y1 = y;
		int x2 = x1 + ImageWidth(immagine);
		int y2 = y1 + ImageHeight(immagine);

		if (x1 < mx && mx < x2)
		{
			if (y1 < my && my < y2)
			{
				premutoPrima = premutoAdesso;
				return true;
			}
		}
	}
	premutoPrima = premutoAdesso;
	return false;
}

int gestioneAsso(int punteggio, int valore)
{
	int valoreAsso = 1; //valore iniziale dell'asso è 1

	if (valore == 0) //controllo che la carta pescata è un asso
	{
		if (punteggio + 11 <= 21)  //se il punteggio non supera 21 allora l'asso vale 11
		{
			valoreAsso = 11;
		}
	}

	return valoreAsso;  //altrimento vale 1
}

void riavvio(int& seme, int& valore, int& punteggio, int& valoreAsso)
{
	seme = rand() % 4;       // genero la nuova carta
	valore = rand() % 13;    //
	punteggio = 0;           //azzero il punteggio
	valoreAsso = 0;          //azzero il valore dell'asso

	if (valore == 0)             //
	{                            //
		valoreAsso = 11;         //
		punteggio += valoreAsso; //
	}                            //
	else if (valore < 9)         // 
	{                            //     calcolo del punteggio iniziale
		punteggio += valore + 1; //
	}                            //
	else                         //
	{                            //
		punteggio += 10;         //
	}                            //

	Clear(); //cancello tutto lo schermo della partita precedente

	DrawString(50, 50, disegnaContatore(punteggio).c_str(), "Comic Sans MS", 24, White); //disegno il nuovo contatore
	DrawImage(IMM2D_WIDTH - 250, IMM2D_HEIGHT / 2 - 75, copertina); //ridisegno il mazzo
	DrawImage((IMM2D_WIDTH / 2) - 75, IMM2D_HEIGHT / 2, carte[indiceCarta(seme, valore)]); //disegno la nuova prima carta
	DrawImage(50, 150, pulsanti); //ridisegno i pulsanti
}

