#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct
{
    char ean[14];       // EAN (13ti mistny)
    char nazev[50];
    float cena_nakup;   // nakupni cena bez DPH
    float cena_prodej;  // prodejni cena bez DPH
    int   pocet;
    int   dph;          // 0, 12, 21
} Produkt;

Produkt *sklad     = NULL;
int      pocetProduktu = 0;
int      kapacita      = 0;

void zajistiKapacitu()
{
    if (pocetProduktu < kapacita) return;

    int novaKap = (kapacita == 0) ? 8 : kapacita * 2;
    Produkt *tmp = realloc(sklad, novaKap * sizeof(Produkt));
    if (!tmp) { printf("CHYBA PAMETI\n"); exit(1); }
    sklad    = tmp;
    kapacita = novaKap;
}

float sDPH(float cena, int dph)
{
    return cena * (1.0f + dph / 100.0f);
}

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

    printf("\n %-4s | %-13s | %-20s | %8s | %9s | %9s | %9s | %5s | %4s\n",
        "Idx", "EAN", "Nazev",
        "Nak.bDPH", "Prod.bDPH",
        "Nak.sDPH", "Prod.sDPH",
        "Pocet", "DPH%");
    printf("\n");

    for (int i = 0; i < pocetProduktu; i++)
    {
        printf(" %-4d | %-13s | %-20s | %8.2f | %9.2f | %9.2f | %9.2f | %5d | %3d%%\n",
            i,
            sklad[i].ean,
            sklad[i].nazev,
            sklad[i].cena_nakup,
            sklad[i].cena_prodej,
            sDPH(sklad[i].cena_nakup,  sklad[i].dph),
            sDPH(sklad[i].cena_prodej, sklad[i].dph),
            sklad[i].pocet,
            sklad[i].dph);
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
            printf("[%d] %s | EAN: %s | Nakup: %.2f | Prodej: %.2f (s DPH: %.2f) | KS: %d | DPH: %d%%\n",
                i, sklad[i].nazev, sklad[i].ean,
                sklad[i].cena_nakup,
                sklad[i].cena_prodej,
                sDPH(sklad[i].cena_prodej, sklad[i].dph),
                sklad[i].pocet, sklad[i].dph);
            return;
        }
    }
    printf("PRODUKT NEEXISTUJE\n");
}

void vyhledavaniCena()
{
    float cenaMin, cenaMax;
    printf("ZADEJTE MINIMALNI CENU (prodejni bez DPH): ");
    scanf("%f", &cenaMin);
    printf("ZADEJTE MAXIMALNI CENU (prodejni bez DPH): ");
    scanf("%f", &cenaMax);

    int nalezeno = 0;
    for (int i = 0; i < pocetProduktu; i++)
    {
        if (sklad[i].cena_prodej >= cenaMin && sklad[i].cena_prodej <= cenaMax)
        {
            printf("PRODUKT NALEZEN\n");
            printf("[%d] %s | Prodej: %.2f | s DPH: %.2f\n",
                i, sklad[i].nazev,
                sklad[i].cena_prodej,
                sDPH(sklad[i].cena_prodej, sklad[i].dph));
            nalezeno++;
        }
    }

    if (nalezeno == 0)
        printf("ZADNE PRODUKTY\n");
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

    Produkt *p = &sklad[index];
    printf("INFORMACE O PRODUKTU:\n");
    printf("  Index        : %d\n",   index);
    printf("  EAN          : %s\n",   p->ean);
    printf("  Nazev        : %s\n",   p->nazev);
    printf("  DPH sazba    : %d%%\n", p->dph);
    printf("  Nakup  bez DPH: %.2f Kc\n", p->cena_nakup);
    printf("  Nakup  s  DPH: %.2f Kc\n", sDPH(p->cena_nakup, p->dph));
    printf("  Prodej bez DPH: %.2f Kc\n", p->cena_prodej);
    printf("  Prodej s  DPH: %.2f Kc\n", sDPH(p->cena_prodej, p->dph));
    printf("  Pocet KS     : %d\n",   p->pocet);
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

    printf("ZADEJTE NOVY EAN: ");
    do {
        printf("EAN PRODUKTU (13 cislic): ");
        scanf("%s", sklad[pocetProduktu].ean);
        if (strlen(sklad[pocetProduktu].ean) != 13)
            printf("CHYBA: EAN musi mit 13 cislic\n");
    } while (strlen(sklad[pocetProduktu].ean) != 13);

    printf("ZADEJTE NOVY NAZEV: ");
    scanf("%s", sklad[index].nazev);

    printf("ZADEJTE NOVOU NAKUPNI CENU (bez DPH): ");
    scanf("%f", &sklad[index].cena_nakup);

    printf("ZADEJTE NOVOU PRODEJNI CENU (bez DPH): ");
    scanf("%f", &sklad[index].cena_prodej);

    printf("ZADEJTE NOVY POCET: ");
    scanf("%d", &sklad[index].pocet);

    printf("ZADEJTE SAZBU DPH (0 / 12 / 21): ");
    scanf("%d", &sklad[index].dph);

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
        sklad[i] = sklad[i + 1];

    pocetProduktu--;
    printf("PRODUKT BYL USPESNE ODSTRANEN\n");
}

void pridaniProduktu()
{
    zajistiKapacitu();

    printf("EAN PRODUKTU (13 cislic): ");
    do {
        printf("EAN PRODUKTU (13 cislic): ");
        scanf("%s", sklad[pocetProduktu].ean);
        if (strlen(sklad[pocetProduktu].ean) != 13)
            printf("CHYBA: EAN musi mit presne 13 cislic, zkuste znovu\n");
    } while (strlen(sklad[pocetProduktu].ean) != 13);

    printf("NAZEV PRODUKTU: ");
    scanf("%s", sklad[pocetProduktu].nazev);

    printf("NAKUPNI CENA (bez DPH): ");
    scanf("%f", &sklad[pocetProduktu].cena_nakup);

    printf("PRODEJNI CENA (bez DPH): ");
    scanf("%f", &sklad[pocetProduktu].cena_prodej);

    printf("POCET KUSU: ");
    scanf("%d", &sklad[pocetProduktu].pocet);

    printf("SAZBA DPH (0 / 12 / 21): ");
    scanf("%d", &sklad[pocetProduktu].dph);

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
            case '1': seznamProduktu();     break;
            case '2': vyhledavaniNazev();   break;
            case '3': vyhledavaniCena();    break;
            case '4': detaily();            break;
            case '5': odstraneniProduktu(); break;
            case '6': upravaProduktu();     break;
            case '7': pridaniProduktu();    break;
            case 'X': break;
            case 'x': break;
            default: printf("NEVALIDNI VOLBA\n");
        }
    } while (volba != 'X' && volba != 'x');

    free(sklad);
    return 0;
}