#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Element* pozicija;

struct Element
{
	int broj;
	int prioritet;
	pozicija next;
};

pozicija stvEl(int broj, int prioritet);
int slucBr(void);
int slucPrioritet(void);
int ispisStog(pozicija prvi);
int ispisRed(pozicija prva);

int pushCirk(pozicija head, int* brojel, int maxel, int br);
int popCirk(pozicija head, int* brojel);

int pushPrioritet(pozicija head, int br, int prioritet);
int popPrioritet(pozicija head);

int main()
{
	struct Element headStog;
	headStog.broj = 0;
	headStog.prioritet = 0;
	headStog.next = NULL;

	struct Element headRed;
	headRed.broj = 0;
	headRed.prioritet = 0;
	headRed.next = NULL;

	int brel=0;
	int maxel = 0;
	int izbor, podizbor;

	srand((unsigned)time(NULL));

	do 
	{
		printf("Unesi maksimalni broj elemenata: ");
		scanf("%d",&maxel);
	} while (maxel < 1);

	do
	{
		printf("Mozete birati:\n");
		printf("0-izlaz\t1-cirkluarni stog\t2-Red s prioritetom\n");
		printf("Vas izbor je: ");
		scanf("%d",&izbor);

		switch(izbor)
		{ 
			case 1:
				do
				{
					printf("Mozete birati izmedu:\n");
					printf("0-natrag\t1-push\t2-pop\t3-ispis\n");
					printf("Vas izbor je: ");
					scanf("%d", &podizbor);

					if (podizbor == 1)
						pushCirk(&headStog, &brel, maxel, slucBr());
					else if (podizbor == 2)
						popCirk(&headStog, &brel);
					else if (podizbor == 3)
						ispisStog(headStog.next);

				} while (podizbor!=0);
				break;
			case 2:
				do
				{
					printf("Mozete birati izmedu:\n");
					printf("0-natrag\t1-push\t2-pop\t3-ispis\n");
					printf("Vas izbor je: ");
					scanf("%d", &podizbor);

					if (podizbor == 1)
						pushPrioritet(&headRed,slucBr(), slucPrioritet());
					else if (podizbor == 2)
						popPrioritet(&headRed);
					else if (podizbor == 3)
						ispisRed(headRed.next);

				} while (podizbor != 0);
				break;
		}
	} while (izbor != 0);

	while (headStog.next != NULL)
		popCirk(&headStog,&brel);
	while (headRed.next != NULL)
		popPrioritet(&headRed);

	return 0;
}



pozicija stvEl(int broj, int prioritet)
{
	pozicija novo = (pozicija)malloc(sizeof(struct Element));
	if (novo == NULL)
	{
		printf("Greska pri alokaciji!");

		return -1;
	}

	novo->broj = broj;
	novo->prioritet = prioritet;
	novo->next = NULL;

	return novo;
}

int slucBr(void)
{
	return rand() % 91 + 10;
}

int slucPrioritet(void)
{
	return rand() % 5 + 1;
}



int ispisStog(pozicija prvi)
{
	if (prvi == NULL)
	{
		printf("Stog je prazan\n");
		return 0;
	}

	printf("(vrh)");
	while (prvi != NULL)
	{
		printf("%d ",prvi->broj);
		prvi = prvi->next;
	}
	printf("(dno)\n");

	return 0;
}
int ispisRed(pozicija prva)
{
	if (prva == NULL)
	{
		printf("Red je prazan\n");
		return 0;
	}

	printf("(broj, prioritet):");
	while (prva != NULL)
	{
		printf("%d,%d ", prva->broj,prva->prioritet);
		prva = prva->next;
	}
	printf("\n");

	return 0;
}


int pushCirk(pozicija head, int* brojel, int maxel, int br)
{
	pozicija novi = stvEl(br, 0);
	pozicija prije = head;
	pozicija zadnji = NULL;

	if (novi == NULL)
		return -1;

	if((*brojel) >= maxel && head->next != NULL)
	{
		while (prije->next->next != NULL)
			prije = prije->next;

		zadnji = prije->next;
		prije->next = NULL;

		printf("Stog je pun, prebrisan je najstariji element: %d\n",zadnji->broj );
		free(zadnji);
		(*brojel)--;
	}

	novi->next = head->next;
	head->next = novi;
	(*brojel)++;

	printf("Push na stog: %d\n",br);
	return 0;
}
int popCirk(pozicija head, int* brojel)
{
	pozicija temp = head->next;

	if (temp == NULL)
	{
		printf("Stog je prazan\n");
		return -2;
	}

	head->next = temp->next;
	printf("Pop sa stoga: %d\n",temp->broj);
	free(temp);
	(*brojel)--;

	return 0;
}


int pushPrioritet(pozicija head, int br, int prioritet)
{
	pozicija novi = stvEl(br, prioritet);
	pozicija tren = head;
	

	if (novi == NULL)
		return -1;

	
	while (tren->next != NULL && tren->next->prioritet >= prioritet)
			tren = tren->next;

	novi->next = tren->next;
	tren->next = novi;

	printf("Push na stog: broj %d, prioritet %d\n", br,prioritet);
	return 0;
}
int popPrioritet(pozicija head)
{
	pozicija temp = head->next;

	if (temp == NULL)
	{
		printf("Red je prazan\n");
		return -2;
	}

	head->next = temp->next;
	printf("Pop iz reda:broj %d, prioritet %d\n",temp->broj, temp->prioritet);
	free(temp);

	return 0;
}
