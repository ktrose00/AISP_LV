#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Element* pozicija;

typedef struct Element
{
	int broj;
	pozicija next;
};

pozicija stvoriEl(int broj);
int Ispis(pozicija head);
int SlucBr(void);

int pushStog(pozicija head, int broj);
int popStog(pozicija head);

int pushRed(pozicija head, int broj);
int popRed(pozicija head);

int main()
{
	struct Element headStog;
	headStog.next = NULL;
	headStog.broj = 0;

	struct Element headRed;
	headRed.next = NULL;
	headRed.broj = 0;

	int izbor, podizbor;

	srand((unsigned)time(NULL));

	do
	{
		printf("Mozete birati između: \n");
		printf("0-izlaz\t1-Stog\t2-red\n");
		printf("Vas izbor je: \n");
		scanf("%d", &izbor);

		switch (izbor) 
		{
			case 1:
				do
				{
					printf("Za Stog mozete birati izmedu: \n");
					printf("0-Natrag\n1-Push\n2-Pop\n3-Ispis\n");
					printf("Vas odabir je je: \n");
					scanf("%d", &podizbor);

					if (podizbor == 1)
						pushStog(&headStog, SlucBr());
					else if (podizbor == 2)
						popStog(&headStog);
					else if (podizbor == 3)
						Ispis(headStog.next);

				} while (podizbor != 0);
				break;

			case 2:
				do
				{
					printf("Za Red mozete birati izmedu: \n");
					printf("0-Natrag\n1-Push\n2-Pop\n3-Ispis\n");
					printf("Vas odabir je je: \n");
					scanf("%d", &podizbor);

					if (podizbor == 1)
						pushRed(&headRed, SlucBr());
					else if (podizbor == 2)
						popRed(&headRed);
					else if (podizbor == 3)
						Ispis(headRed.next);

				} while (podizbor != 0);
				break;
		}
	} while (izbor != 0);

	while (headStog.next != NULL)
		popStog(&headStog);
	while (headRed.next != NULL)
		popRed(&headRed);

	return 0;
}


pozicija stvoriEl(int broj)
{
	pozicija NovEl = (pozicija)malloc(sizeof(struct Element));

	if (NovEl == NULL)
	{
		printf("Greska pri alokaciji memorije!");
		return NULL;
	}

	NovEl->broj = broj;
	NovEl->next = NULL;

	return NovEl;
}

int Ispis(pozicija prvi)
{
	if (prvi == NULL)
	{
		printf("Prazno.\n");
		return 0;
	}

	while (prvi != NULL)
	{
		printf("%d,",prvi->broj);
		prvi = prvi->next;
	}
	printf("\n");
	return 0;
}

int SlucBr(void)
{
	return rand() % 91 + 10;
}

//-----------------------Funkcije za stog i red-------------------------------//

int pushStog(pozicija head, int broj)
{
	pozicija novi = stvoriEl(broj);
	if (novi == NULL)
		return -1;
	if (novi->broj > 10 && novi->broj < 100)
	{
		novi->next = head->next;
		head->next = novi;
	}

	printf("Push na stog je: %d\n", broj);
	return 0;
}

int popStog(pozicija head)
{
	pozicija temp = head->next;

	if (temp == NULL)
	{
		printf("Stog je prazan");
		return -1;
	}

	head->next = temp->next;
	printf("Pop sa stoga: %d\n", temp->broj);
	free(temp);
	return 0;
}

int pushRed(pozicija head, int broj)
{
	pozicija novi = stvoriEl(broj);
	pozicija zadnji = head;

	if (novi == NULL)
		return -1;

	while (zadnji->next != NULL)
		zadnji = zadnji->next;

	zadnji->next = novi;
	
	printf("Push u red je: %d\n", broj);
	return 0;
}

int popRed(pozicija head)
{
	pozicija temp = head->next;

	if (temp == NULL)
	{
		printf("Red je prazan");
		return -1;
	}

	head->next = temp->next;
	printf("Pop sa Reda: %d\n", temp->broj);
	free(temp);
	return 0;
}

