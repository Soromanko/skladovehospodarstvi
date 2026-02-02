#include <stdio.h>
#include <string.h>

typedef struct
{
    char nazev[50];
    float cena;
    int pocet;
} Produkt;

Produkt sklad[50];
int pocetProduktu = 0;

void menu()
{
    printf("---VITEJTE VE SKLADOVEM HOSPODARSTVI---\n");
    printf("\n");
    printf("1 - VSECHNY PRODUKTY\n");
    printf("2 - HLEDAT PRODUKT PODLE JMENA\n");
    printf("3 - HLEDAT PRODUKT PODLE CENY\n");
    printf("4 - DETAIL PRODUKTU\n");
    printf("5 - ODSTRANIT PRODUKT\n");
    printf("6 - UPRAVIT PRODUKT\n");
    printf("7 - PRIDAT PRODUKT\n");
    printf("X - UKONCIT\n");
    printf("VYBERTE POLOZKU Z MENU ZADANIM CISLA: \n");
    printf("\n");
}

    void seznamProduktu()
    {
        if (pocetProduktu == 0)
        {
            printf("PRAZDNY SKLAD\n");
            return;
        }

        printf("\n Index | Nazev | Cena | Pocet \n");
        printf("\n");
        for (int i = 0; i < pocetProduktu; i++)
        {
            printf("%d | %s | %.2f | %d \n", i, sklad[i].nazev, sklad[i].cena, sklad[i].pocet);
        }
    }

void vyhledavaniNazev()
{
    char hledanyNazev[50];
    printf("PROSIM ZADEJTE NAZEV HLEDANEHO PRODUKTU: ");
    scanf("%s", hledanyNazev);

    for (int i = 0; i < pocetProduktu; i++)
    {
        if (strcmp(sklad[i].nazev, hledanyNazev) == 0)
        {
            printf("PRODUKT NALEZEN\n");
            printf("INFORMACE O PRODUKTU: \n");
            printf("[%d] %s | %.2f | %d\n", i, sklad[i].nazev, sklad[i].cena, sklad[i].pocet);
            return;
        }
    }
    printf("PRODUKT NEEXISTUJE\n");
}

void vyhledavaniCena()
{
    float cenaMin, cenaMax;
    printf("ZADEJTE MINIMALNI CENU: ");
    scanf("%f", &cenaMin);
    printf("ZADEJTE MAXIMALNI CENU: ");
    scanf("%f", &cenaMax);

    int nalezeno = 0;
    for (int i = 0; i < pocetProduktu; i++)
    {
        if (sklad[i].cena >= cenaMin && sklad[i].cena <= cenaMax)
        {
            printf("PRODUKT NALEZEN\n");
            printf("INFORMACE O PRODUKTU: \n");
            printf("[%d] %s | %.2f | %d\n", i, sklad[i].nazev, sklad[i].cena, sklad[i].pocet);
            nalezeno++;
        }
    }

    if (nalezeno == 0)
    {
            printf("ZADNE PRODUKTY\n");
    }
}

void detaily()
{
    int index;
    printf("ZADEJTE INDEX PRODUKTU: ");
    scanf("%d", &index);

    if (index < 0 || index >= pocetProduktu)
    {
        printf("NEVALIDNI INDEX\n");
        return;
    }

    printf("INFORMACE O PRODUKTU: \n");
    printf("[%d] %s | %.2f | %d\n", index, sklad[index].nazev, sklad[index].cena, sklad[index].pocet);
}

void upravaProduktu()
{
    int index;
    printf("ZADEJTE INDEX PRODUKTU: ");
    scanf("%d", &index);

    if (index < 0 || index >= pocetProduktu)
    {
        printf("NEVALIDNI INDEX\n");
        return;
    }

    printf("ZADEJTE NOVY NAZEV: ");
    scanf("%s", sklad[index].nazev);

    printf("ZADEJTE NOVOU CENU: ");
    scanf("%f", &sklad[index].cena);

    printf("ZADEJTE NOVY POCET: ");
    scanf("%d", &sklad[index].pocet);

    printf("PRODUKT BYL USPESNE UPRAVEN\n");
}

void odstraneniProduktu()
{
    int index;
    printf("ZADEJTE INDEX PRODUKTU: ");
    scanf("%d", &index);

    if (index < 0 || index >= pocetProduktu)
    {
        printf("NEVALIDNI INDEX\n");
        return;
    }

    for (int i = index; i < pocetProduktu - 1; i++)
    {
        sklad[i] = sklad[i + 1];
    }

    pocetProduktu--;
    printf("PRODUKT BYL USPESNE ODSTRANEN\n");
}

void pridaniProduktu()
{
    if (pocetProduktu >= 50)
    {
        printf("SKLAD JE PLNY\n");
        return;
    }

    printf("NAZEV PRODUKTU: ");
    scanf("%s", sklad[pocetProduktu].nazev);
    printf("CENA PRODUKTU: ");
    scanf("%f", &sklad[pocetProduktu].cena);
    printf("POCET KUSU: ");
    scanf("%d", &sklad[pocetProduktu].pocet);
    pocetProduktu++;
    printf("PRODUKT BYL USPESNE PRIDAN\n");
}

int main()
{
    char volba;

    do
    {
        menu();
        scanf(" %c", &volba);

        switch (volba)
        {
            case '1': seznamProduktu(); break;
            case '2': vyhledavaniNazev(); break;
            case '3': vyhledavaniCena(); break;
            case '4': detaily(); break;
            case '5': odstraneniProduktu(); break;
            case '6': upravaProduktu(); break;
            case '7': pridaniProduktu(); break;
            case 'X': break;
            case 'x': break;
        default: printf("NEVALIDNI VOLBA\n");
        }
    } while (volba != 'X' && volba != 'x');

    return 0;
}