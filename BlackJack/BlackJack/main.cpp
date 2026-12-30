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
Image pulsanteStai;
bool premutoPrima = false;
int semiGiocatore[52];  
int valoriGiocatore[52]; 
int numeroCarte = 0;
int prossimaCarta = 0;
int	mazzo[52];
bool partitaTerminata = false;
int semiBanco[52];
int valoriBanco[52];
int numeroCarteBanco = 0;
bool mostraCarteBanco = 0;
int opacitaNero = 0;
bool fadeInAttivo = false;
string risultatoPartita = "";

int xMazzo = IMM2D_WIDTH - 250;
int yMazzo = IMM2D_HEIGHT / 2 - 150;

int xRiavvia = 10;
int yRiavvia = 30;

int xStai = 10;
int yStai = 400;

int xContatoreGiocatore = IMM2D_WIDTH / 2;
int yContatoreGiocatore = IMM2D_HEIGHT - 100;

int xContatoreBanco = IMM2D_WIDTH / 2;
int yContatoreBanco = 25;

int xCarteGiocatore = IMM2D_WIDTH / 2-50;
int yCarteGiocatore = IMM2D_HEIGHT / 2 + 150;

int xCarteBanco = IMM2D_WIDTH / 2 - 110;
int yCarteBanco = 125;

int sovrapposizioneCarte = 125;

int xRisultato = IMM2D_WIDTH / 2 - 150;
int yRisultato = IMM2D_HEIGHT / 2 - 50;


void nuovaPartita(); //funzione per avviare una nuova partita e gestire il gioco
void caricaCarte(); //carica le 52 immagini delle carte
void caricaCopertina(); //carica l'immagine della copertina
void caricaPulsanti(); //carica l'immagine dei pulsanti
void caricaPulsanteStai();
int indiceCarta(int seme, int valore); //serve a calcolare la posizione della carta all'interno del vettore carte
string disegnaContatore(int valore); //converte il punteggio in stringa
bool gestisciClick(int x, int y, Image immagine, bool& premutoPrima); //gestisce il click della copertina o dei pulsanti
void riavvio(int& punteggio, int& punteggioBanco); //se viene premuto il pulsante viene avviata una nuova partita
int calcolaValore(int valore); //per non ripetere i controlli
void distribuisciCarte(int semiGiocatore[], int valoriGiocatore[], int& numeroCarte, int& punteggio);
void mescolaMazzo();
bool pescaCarta(int semiGiocatore[], int valoriGiocatore[], int& numeroCarte);
int calcolaPunteggio(int valoriGiocatore[], int numeroCarte);
void disegnaPartita(int punteggio, int punteggioBanco);
void distribuisciBanco();
void disegnaBanco(int punteggioBanco);
void turnoBanco();
string determinaVincitore(int punteggioGiocatore, int punteggioBanco);
void disegnaOscuramento();
void disegnaRisultato();

void run()
{
	srand(time(NULL));
	
	caricaCarte();
	caricaCopertina();
	caricaPulsanti();
	caricaPulsanteStai();

	UseDoubleBuffering(true);

	nuovaPartita();

}

void nuovaPartita()
{
	int punteggio = 0;
	bool premutoPrimaCarta = false;    //variabili per controllare se è stata cliccata la copertina o un pulsante
	bool premutoPrimaRiavvio = false;
	bool premutoPrimaStai = false;
	mostraCarteBanco = false;
	partitaTerminata = false;
	risultatoPartita = "";
	opacitaNero = 0;
	fadeInAttivo = false;

	mescolaMazzo();

	distribuisciCarte(semiGiocatore, valoriGiocatore, numeroCarte, punteggio);
	distribuisciBanco();

	int punteggioBanco = calcolaPunteggio(valoriBanco, numeroCarteBanco);
	disegnaPartita(punteggio, punteggioBanco);
	Present();

	if (punteggio == 21)
	{
		partitaTerminata = true;
		risultatoPartita = "BLACK JACK!";
		fadeInAttivo = true;
	}

	while (true)
	{
		if (gestisciClick(xRiavvia, yRiavvia, pulsanti, premutoPrimaRiavvio))  //controllo per vedere se è stato premuto il tasto riavvio
		{
			if (partitaTerminata)
			{
				riavvio(punteggio, punteggioBanco);
				Present();
				Wait(150);
			}
		}

		if (!partitaTerminata)
		{
			if (gestisciClick(xStai, yStai, pulsanteStai, premutoPrimaStai))
			{
				partitaTerminata = true;
				mostraCarteBanco = true;
				turnoBanco();
				punteggioBanco = calcolaPunteggio(valoriBanco, numeroCarteBanco);
				string risultato = determinaVincitore(punteggio, punteggioBanco);
				fadeInAttivo = true;
				disegnaPartita(punteggio, punteggioBanco);
				Present();
			}

			if (gestisciClick(xMazzo, yMazzo, copertina, premutoPrimaCarta))
			{
				if (pescaCarta(semiGiocatore, valoriGiocatore, numeroCarte))
				{
					punteggio = calcolaPunteggio(valoriGiocatore, numeroCarte);
					if (punteggio >= 21)
					{
						partitaTerminata = true;
						if (punteggio == 21)
						{
							fadeInAttivo = true;
							risultatoPartita = "HAI VINTO!";
						}
						else
						{
							fadeInAttivo = true;
							risultatoPartita = "HAI PERSO!";
						}
					}
					int larghezzaCarta = ImageWidth(carte[0]);
					int x = xCarteGiocatore-((numeroCarte - 1) * (larghezzaCarta - sovrapposizioneCarte));

					DrawImage(x, yCarteGiocatore, carte[indiceCarta(semiGiocatore[numeroCarte - 1], valoriGiocatore[numeroCarte - 1])]);
					DrawRectangle(xContatoreGiocatore, yContatoreGiocatore, 65, 55, MakeColor(0, 77, 51)); //cancello il vecchio punteggio
					DrawString(xContatoreGiocatore, yContatoreGiocatore, disegnaContatore(punteggio).c_str(), "Comic Sans MS", 35, White);  //disegno il nuovo contatore
					Present();
				}
			}
		}
		if (punteggio > 21)
		{
			fadeInAttivo = true;
			partitaTerminata = true;
			risultatoPartita = "HAI PERSO!";
		}
		
		if (fadeInAttivo && opacitaNero<180)
		{
				opacitaNero += 3;

				if (opacitaNero > 180)
				{
					opacitaNero = 180;
				}

			disegnaPartita(punteggio, punteggioBanco);
			Present();
		}
		Wait(33);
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

void caricaPulsanteStai()
{
	string nome = "carte/pulsanteStai.png";
	pulsanteStai = LoadImage(nome.c_str());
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

void riavvio(int& punteggio, int& punteggioBanco)
{
	risultatoPartita = "";
	opacitaNero = 0;
	fadeInAttivo = false;
	partitaTerminata = false;
	mostraCarteBanco = false;

	mescolaMazzo();
	distribuisciCarte(semiGiocatore, valoriGiocatore, numeroCarte, punteggio);
	distribuisciBanco();

	punteggioBanco = calcolaPunteggio(valoriBanco, numeroCarteBanco);
	disegnaPartita(punteggio, punteggioBanco);

	if (punteggio == 21)
	{
		partitaTerminata = true;
		risultatoPartita = "Black Jack!";
	}
}

int calcolaValore(int valore)
{
	if (valore == 0)
		return 11;

	if (valore < 9)
		return valore + 1;

	return 10;
}

void distribuisciCarte(int semiGiocatore[], int valoriGiocatore[], int& numeroCarte, int& punteggio)
{
	numeroCarte = 0;
	punteggio = 0;

	for (int i = 0; i < 2; i++)
	{
		pescaCarta(semiGiocatore, valoriGiocatore, numeroCarte);
	}

	punteggio = calcolaPunteggio(valoriGiocatore, numeroCarte);

}

void mescolaMazzo()
{
	for (int i = 0; i < 52; i++)
	{
		mazzo[i] = i;
	}
	for (int i = 51; i > 0; i--)
	{
		int j = rand() % (i + 1);

		int temp = mazzo[i];
		mazzo[i] = mazzo[j];
		mazzo[j] = temp;
	}

	prossimaCarta = 0;
}

bool pescaCarta(int semiGiocatore[], int valoriGiocatore[], int& numeroCarte)
{
	if (prossimaCarta >= 52)
	{
		return false;
	}

	int carta = mazzo[prossimaCarta];
	prossimaCarta++;
	semiGiocatore[numeroCarte] = carta / 13;
	valoriGiocatore[numeroCarte] = carta % 13;

	numeroCarte++;

	return true;
}

int calcolaPunteggio(int valoriGiocatore[], int numeroCarte)
{
	int punteggio = 0;
	int numeroAssi = 0;

	for (int i = 0; i < numeroCarte; i++)
	{
		punteggio += calcolaValore(valoriGiocatore[i]);

		if (valoriGiocatore[i] == 0)
		{
			numeroAssi++;
		}
	}
	while (punteggio > 21 && numeroAssi > 0)
	{
		punteggio -= 10;
		numeroAssi--;
	}

	return punteggio;
}

void disegnaPartita(int punteggio, int punteggioBanco)
{
	Clear(MakeColor(0, 77, 51));
	
	if (mostraCarteBanco)
	{
		DrawString(xContatoreBanco, yContatoreBanco, disegnaContatore(punteggioBanco).c_str(), "Comic Sans MS", 35, White);
	}
	DrawString(xContatoreGiocatore, yContatoreGiocatore, disegnaContatore(punteggio).c_str(), "Comic Sans MS", 35, White);
	DrawImage(xMazzo, yMazzo, copertina);

	for (int i = 0; i < numeroCarte; i++)
	{
		int larghezzaCarta = ImageWidth(carte[0]);
		int x = xCarteGiocatore - (i * (larghezzaCarta - sovrapposizioneCarte));
		DrawImage(x, yCarteGiocatore, carte[indiceCarta(semiGiocatore[i], valoriGiocatore[i])]);
	}

	disegnaBanco(punteggioBanco);
	DrawImage(xRiavvia, yRiavvia, pulsanti);
	DrawImage(xStai, yStai, pulsanteStai);

	disegnaOscuramento();
	disegnaRisultato();
}

void distribuisciBanco()
{
	numeroCarteBanco = 0;

	for (int i = 0; i < 2; i++)
	{
		pescaCarta(semiBanco, valoriBanco, numeroCarteBanco);
	}
}

void disegnaBanco(int punteggioBanco)
{
	int larghezzaCarta = ImageWidth(carte[0]);

	for (int i = 0; i < numeroCarteBanco; i++)
	{
		int x = xCarteBanco + (i * (larghezzaCarta - sovrapposizioneCarte));

		if (i == 1 && !mostraCarteBanco)
		{
			DrawImage(x, yCarteBanco, copertina);
		}
		else
		{
			DrawImage(x, yCarteBanco, carte[indiceCarta(semiBanco[i], valoriBanco[i])]);
		}
	}
}

void turnoBanco()
{
	mostraCarteBanco = true;

	int punteggioBanco = calcolaPunteggio(valoriBanco, numeroCarteBanco);

	while (punteggioBanco < 17)
	{
		if (!pescaCarta(semiBanco, valoriBanco, numeroCarteBanco))
		{
			break;
		}

		punteggioBanco = calcolaPunteggio(valoriBanco, numeroCarteBanco);
	}
}

string determinaVincitore(int punteggioGiocatore, int punteggioBanco)
{
	if (punteggioGiocatore > 21)
	{
		risultatoPartita = "HAI PERSO!";
	}
	else if (punteggioBanco>21)
	{
		risultatoPartita = "HAI VINTO!";
	}
	else if (punteggioGiocatore>punteggioBanco)
	{
		risultatoPartita = "HAI VINTO!";
	}
	else if(punteggioGiocatore<punteggioBanco)
	{
		risultatoPartita = "HAI PERSO!";
	}
	else
	{
		risultatoPartita = "PAREGGIO!";
	}
	return risultatoPartita;
}

void disegnaOscuramento()
{
	if (opacitaNero > 0)
	{
		DrawRectangle(0, 0, IMM2D_WIDTH, IMM2D_HEIGHT, MakeColor(0, 0, 0, opacitaNero));
	}
}

void disegnaRisultato()
{
	if (risultatoPartita != "")
	{
		DrawString(xRisultato, yRisultato, risultatoPartita.c_str(), "Comic Sans MS", 55, White);
	}
}


