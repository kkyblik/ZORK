/* ZORK - Ztracen na letisti
 

Mapa (x = 1-3, y = 1-5), sever = y+1, vychod = x+1:
 
             ^          ^           ^       <- nastup do letadla
    y=5 ║  GATE 1  |  GATE 2  |   GATE 3   ║
        ║ ________   ________   __________ ║
    y=4 ║  Tabule  | DutyFr 1 |  DutyFr 2  ║    ("|" = dvere)
        ╠══════════╬ ________ ╬════════════╣    ("║" = zdi)
    y=3 ║    WC    |   Hala   | Restaurace ║
        ╠══════════╬ ________ ╬════════════╝
    y=2 ║ Prepazka | Kontrola ║
        ║ ________ | ________ ║
    y=1 ║   START  | Kavarna  ║
        ╚══════════╩══════════╝
            x=1        x=2         x=3 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_X 3
#define MAX_Y 5
#define START_CAS 60          /* herni minuty do odletu */

#define CAS_POHYB        2
#define CAS_AKCE         1
#define CAS_LISTEK       3
#define CAS_SPATNA_GATE  5

/* ---------- mapa ---------- */

typedef struct { int x1, y1, x2, y2; } Zed;

/* Nepruchodne hrany mezi sousednimi policky (cervene cary bez dveri) */
static const Zed zdi[] = {
    {1, 2, 1, 3},   /* Prepazka   | WC          */
    {1, 3, 1, 4},   /* WC         | Tabule      */
    {3, 3, 3, 4},   /* Restaurace | Duty free 2 */
};
#define POCET_ZDI (int)(sizeof(zdi) / sizeof(zdi[0]))

static const char *jmena[MAX_Y + 1][MAX_X + 1];
static const char *popisy[MAX_Y + 1][MAX_X + 1];

static int px = 1, py = 1;     /* pozice hrace */
static int cas = START_CAS;
static int gate;               /* 1..3, nahodne pri startu */
static int let;                /* cislo letu na listku */
static int videl_tabuli = 0;
static int hra_bezi = 1;

/* Lety na informacni tabuli jeden z nich bude asi ten hracuv */
static int lety_na_tabuli[3];

static void inicializuj_mapu(void)
{
    jmena[1][1] = "Vstup do letiste (START)";
    popisy[1][1] = "poopis" /*"Automaticke dvere za tebou syci. Vsude spechaji lide s kufry."*/;
    jmena[1][2] = "Kavarna";
    popisy[1][2] = "Voni tu kava. Tady jsi si pred chvili dal espresso...";
    jmena[2][1] = "Prepazka s listky";
    popisy[2][1] = "Urednice za prepazkou vydava palubni listky. Napis 'listek'.";
    jmena[2][2] = "Kontrola pasu a listku";
    popisy[2][2] = "Na sever vede ram detektoru do neverejne casti. Tekutiny zakazany!";
    jmena[3][1] = "WC";
    popisy[3][1] = "Cisto a ticho. Na umyvadle neco lezi.";
    jmena[3][2] = "Hala v neverejne casti";
    popisy[3][2] = "Velka hala s lavickami. Na sever je duty free, na jih kontrola.";
    jmena[3][3] = "Restaurace";
    popisy[3][3] = "Talire, pribory, hluk. Cisnik prave sklizi stoly.";
    jmena[4][1] = "Informacni tabule";
    popisy[4][1] = "Obri tabule s odlety. Napis 'cti', abys zjistil svou GATE.";
    jmena[4][2] = "Duty free - prvni cast";
    popisy[4][2] = "Parfemy a kosmetika. Prodavacka ti nabizi vzorek.";
    jmena[4][3] = "Duty free - druha cast";
    popisy[4][3] = "Cokolada a predrazeny alkohol.";
    jmena[5][1] = "GATE 1";
    popisy[5][1] = "Nastup do letadla je na sever.";
    jmena[5][2] = "GATE 2";
    popisy[5][2] = "Nastup do letadla je na sever.";
    jmena[5][3] = "GATE 3";
    popisy[5][3] = "Nastup do letadla je na sever.";
}

static int je_policko(int x, int y)
{
    if (x < 1 || x > MAX_X || y < 1 || y > MAX_Y) return 0;
    if (x == 3 && y < 3) return 0;          /* prava dolni cast neexistuje */
    return 1;
}

static int je_zed(int x1, int y1, int x2, int y2)
{
    for (int i = 0; i < POCET_ZDI; i++) {
        const Zed *z = &zdi[i];
        if ((z->x1 == x1 && z->y1 == y1 && z->x2 == x2 && z->y2 == y2) ||
            (z->x1 == x2 && z->y1 == y2 && z->x2 == x1 && z->y2 == y1))
            return 1;
    }
    return 0;
}

static int lze_jit(int x, int y, int dx, int dy)
{
    if (y == MAX_Y && dy == 1) return 1;    /* z GATE vede cesta k letadlu */
    return je_policko(x + dx, y + dy) && !je_zed(x, y, x + dx, y + dy);
}

static void popis_mistnost(void)
{
    printf("\n== %s ==  (X=%d, Y=%d)\n", jmena[py][px], px, py);
    printf("%s\n", popisy[py][px]);

    printf("Vychody:");
    if (lze_jit(px, py, 0, 1))  printf(" sever ↑");
    if (lze_jit(px, py, 0, -1)) printf(" jih ↓");
    if (lze_jit(px, py, 1, 0))  printf(" vychod →");
    if (lze_jit(px, py, -1, 0)) printf(" zapad ←");
    printf("\n");
}

static void vypis_mapu(void)
{
    /*mozna pro ulehčeni hry*/
}

/* Informacni tabule (1,4) */
static void cti_tabuli(void)
{
    if (px != 1 || py != 4) { printf("Neni tu nic ke cteni.\n"); return; }
    cas -= CAS_AKCE;
    printf("+---------- ODLETY ----------+\n");
    for (int i = 0; i < 3; i++)
        printf("|  OK%d    ->    GATE %d      |\n", lety_na_tabuli[i], i + 1);
    printf("+----------------------------+\n");

    printf("Tvuj let OK%d odlita z GATE %d.\n", let, gate);
    videl_tabuli = 1;
}

/* Nastup do letadla z GATE */
static void nastup(void)
{

    printf("\n*** Nastupujes do letadla OK%d se vsemi vecmi. Zbyvalo %d minut. VYHRAL JSI! ***\n",
           let, cas);
    hra_bezi = 0;
}

static void jdi(int dx, int dy)
{
    if (py == MAX_Y && dy == 1) { nastup(); return; }

    if (!lze_jit(px, py, dx, dy)) {
        printf("Tudy cesta nevede.\n");
        return;
    }
    
    px += dx;
    py += dy;
    cas -= CAS_POHYB;
    popis_mistnost();
}

static void napoveda(void)
{
    printf("Prikazy:\n"
           "  sever/s, jih/j, vychod/v, zapad/z   (nebo: jdi <smer>)\n"
           "  inventar/i, mapa/m, cas, napoveda/h, konec/q\n");
}

static int smer(const char *s, int *dx, int *dy)
{
    *dx = *dy = 0;
    if      (!strcmp(s, "s") || !strcmp(s, "sever"))  *dy = 1;
    else if (!strcmp(s, "j") || !strcmp(s, "jih"))    *dy = -1;
    else if (!strcmp(s, "v") || !strcmp(s, "vychod")) *dx = 1;
    else if (!strcmp(s, "z") || !strcmp(s, "zapad"))  *dx = -1;
    else return 0;
    return 1;
}

static void zpracuj(const char *prikaz, const char *objekt)
{
    int dx, dy;

    if (smer(prikaz, &dx, &dy))                         jdi(dx, dy);
    else if (!strcmp(prikaz, "jdi")) {
        if (smer(objekt, &dx, &dy)) jdi(dx, dy);
        else printf("Kam? (sever, jih, vychod, zapad)\n");
    }

    else if (!strcmp(prikaz, "q") || !strcmp(prikaz, "konec"))     { printf("Vzdal jsi to.\n"); hra_bezi = 0; }
    else printf("Nerozumim. Napis 'napoveda'.\n");
}

int main(void)
{
    char radek[128], prikaz[32], objekt[32];

    srand((unsigned)time(NULL));
    inicializuj_mapu();

    printf("=== ZTRACEN NA LETISTI ===\n"
           "Do odletu zbyva %d minut. Nekde jsi zapomnel pas, penezenku  , atd...\n"
           "type shit Pohni si!\n", START_CAS);
    /* napoveda(); */
    popis_mistnost();

    while (hra_bezi && cas > 0) {
        printf("\n[%d min] > ", cas);
        if (!fgets(radek, sizeof radek, stdin)) break;

        for (char *c = radek; *c; c++) *c = (char)tolower((unsigned char)*c);
        prikaz[0] = objekt[0] = '\0';
        sscanf(radek, "%31s %31s", prikaz, objekt);
        if (!prikaz[0]) continue;

        zpracuj(prikaz, objekt);
    }

    if (hra_bezi && cas <= 0)
        printf("\nZ amplionu: \"Posledni vyzva pro let OK%d... gate closed.\"\n"
               "Letadlo ti uletelo. KONEC HRY.\n", let);

    return 0;
}