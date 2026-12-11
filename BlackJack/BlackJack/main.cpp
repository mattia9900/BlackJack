#define IMM2D_IMPLEMENTATION
#define IMM2D_WIDTH 500
#define IMM2D_HEIGHT 350
#include "immediate2d (1).h"
#include <iostream>
#include <string>
using namespace std;

string semi[4] = { "cuori", "quadri", "fiori", "picche" };
string valori[13] = { "asso", "2", "3", "4", "5", "6", "7", "8", "9", "10", "jack", "donna", "re" };
Image carte[52];
Image copertina;

void caricaCarte();
void caricaCopertina();
int indiceCarta(int seme, int valore);

void run()
{
	srand(time(NULL));
	int seme = rand() % 4;
	int valore = rand() % 13;
	caricaCopertina();
	caricaCarte();	
	DrawImage(IMM2D_WIDTH-150, IMM2D_HEIGHT/2-75, copertina);
	DrawImage((IMM2D_WIDTH/2)-25, IMM2D_HEIGHT/2, carte[indiceCarta(seme, valore)]);
		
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
	string nome = "carte/copertina.jpg";
	copertina=LoadImage(nome.c_str());
}

int indiceCarta(int seme, int valore)
{
	return seme * 13 + valore;
}