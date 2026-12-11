#define IMM2D_IMPLEMENTATION
#define IMM2D_WIDTH 350
#define IMM2D_HEIGHT 200
#include "immediate2d (1).h"
#include <iostream>
#include <string>
using namespace std;

string semi[4] = { "cuori", "quadri", "fiori", "picche" };
string valori[13] = { "asso", "2", "3", "4", "5", "6", "7", "8", "9", "10", "jack", "donna", "re" };
Image carte[52];

void caricaCarte();
int indiceCarta(int seme, int valore);

void run()
{
	caricaCarte();
	DrawImage(100, 100, carte[indiceCarta(0, 6)]);
}

void caricaCarte()
{

	int posizione = 0;

	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 13; j++)
		{
			string nome = "carte/" + valori[j] + "/" + semi[i] + ".png";
		
			carte[posizione] = LoadImage(nome.c_str());

			posizione++;
		}
	}

}

int indiceCarta(int seme, int valore)
{
	return seme * 13 + valore;
}