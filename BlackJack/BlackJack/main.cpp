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
bool premutoPrima = false;

void caricaCarte();
void caricaCopertina();
int indiceCarta(int seme, int valore);
string disegnaContatore(int valore);
bool gestisciClick(int xCopertina, int yCopertina, int seme, int valore);
int gestioneAsso(int punteggio, int valore);

void run()
{
	srand(time(NULL));

	int seme = rand() % 4;
	int valore = rand() % 13;
	int punteggio = 0;
	int valoreAsso = 0;

	if (valore == 0)
	{
		valoreAsso = 11;
		punteggio += valoreAsso;
	}
	if (valore < 9)
	{
		punteggio += valore + 1;
	}
	else
	{
		punteggio += 10;
	}
	
	caricaCopertina();
	caricaCarte();
	
	DrawString(50, 50, disegnaContatore(punteggio).c_str(), "Comic Sans MS", 24, White);
	DrawImage(IMM2D_WIDTH-250, IMM2D_HEIGHT/2-75, copertina);
	DrawImage((IMM2D_WIDTH/2)-75, IMM2D_HEIGHT/2, carte[indiceCarta(seme, valore)]);

	while (true)
	{
		if (punteggio <= 21)
		{
			if (gestisciClick(IMM2D_WIDTH - 250, IMM2D_HEIGHT / 2 - 75, seme, valore))
			{
				seme = rand() % 4;
				valore = rand() % 13;

				if (valore == 0)
				{
					valoreAsso = gestioneAsso(punteggio, valore);
					punteggio += valoreAsso;
				}

				if (valore < 9)
				{
					punteggio += valore + 1;
				}
				else
				{
					punteggio += 10;
				}
				DrawImage((IMM2D_WIDTH / 2) - 25, IMM2D_HEIGHT / 2, carte[indiceCarta(seme, valore)]);
				DrawRectangle(50, 50, 50, 50, Black);
				DrawString(50, 50, disegnaContatore(punteggio).c_str(), "Comic Sans MS", 24, White);
			}
			Wait(33);
		}
		else
		{
			DrawString(45, 100, "Hai perso!", "Comic Sans MS", 10, White);
		}
	}
	
}

void caricaCarte()
{

	int posizione = 0;

	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 13; j++)
		{
			string nome = "carte/" + valori[j] + "_" + semi[i] + ".png";
		
			carte[posizione] = LoadImage(nome.c_str());

			posizione++;
		}
	}

}

void caricaCopertina()
{
	string nome = "carte/copertina.png";
	copertina=LoadImage(nome.c_str());
}

int indiceCarta(int seme, int valore)
{
	return seme * 13 + valore;
}

string disegnaContatore(int valore)
{
	string str = "";

	str += to_string(valore);

	return str;
}

bool gestisciClick(int xCopertina, int yCopertina, int seme, int valore)
{
	bool premutoAdesso = LeftMousePressed();

	if (premutoAdesso == true && !premutoPrima)
	{
		int mx = MouseX();
		int my = MouseY();

		int x1 = xCopertina;
		int y1 = yCopertina;
		int x2 = x1 + ImageWidth(copertina);
		int y2 = y1 + ImageHeight(copertina);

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
	int valoreAsso = 0;

	if (valore == 0)
	{
		if (valore + punteggio <= 21)
		{
			valoreAsso == 11;
		}
	}

	return valoreAsso;
}

