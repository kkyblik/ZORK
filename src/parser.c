#include "parser.h"
#include <ctype.h>
#include <string.h>

// ============================================================================
// 1. SEZNAMY POVOLENÝCH PŘÍKAZŮ (slovník našeho parseru)
// ============================================================================

// Pohyb po letišti
static const char *DIRECTIONS[] = {"north", "south", "east", "west", NULL};

// Jednoslovné příkazy
static const char *SINGLE_VERBS[] = {"look", "inventory", "save", "restore", "help", "quit", NULL};

// Dvouslovné příkazy (hráč musí napsat sloveso + konkrétní předmět)
static const char *OBJECT_VERBS[] = {"take", "drop", "use", "open", "read", NULL};

// ============================================================================
// 2. POMOCNÉ FUNKCE
// ============================================================================

/**
 * Pomocná funkce: Ověří, zda se hledané slovo nachází v daném seznamu.
 * Vrací 1 (ano, našlo se) nebo 0 (ne, neznámé slovo).
 */
static int is_in_list(const char *word, const char *list[]) {
    for (int i = 0; list[i] != NULL; i++) {
        if (strcmp(word, list[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

/**
 * Pomocná funkce: Upraví text od hráče (src) a uloží ho do čistého pole (dest).
 * Převede všechna velká písmena na malá a smaže neviditelný znak odentrování (\n).
 */
static void clean_string(const char *src, char *dest, int max_len) {
    int j = 0;
    for (int i = 0; src[i] != '\0' && j < max_len - 1; i++) {
        if (src[i] == '\n' || src[i] == '\r') {
            continue; // Přeskočíme znak nového řádku
        }
        dest[j++] = (char)tolower((unsigned char)src[i]);
    }
    dest[j] = '\0'; // Ukončíme čistý text povinnou nulou
}

// ============================================================================
// 3. HLAVNÍ FUNKCE PARSERU
// ============================================================================

/**
 * Rozebere vstupní řádek od uživatele (raw_input) na sloveso a objekt.
 * Vrací vyplněnou strukturu Command (s valid = 1 pro platný příkaz, nebo valid = 0 pro chybu).
 */
Command parse_input(const char *raw_input) {
    // Připravíme prázdnou strukturu Command (výchozí stav je chyba: valid = 0)
    Command cmd;
    strcpy(cmd.verb, "");
    strcpy(cmd.object, "");
    cmd.valid = 0;

    // Krok 1: Očistíme vstup (zmenšíme písmena a odstraníme odentrování)
    char cleaned[32];
    clean_string(raw_input, cleaned, sizeof(cleaned));

    // Krok 2: Rozdělíme vyčištěný text podle mezer na první a druhé slovo
    char *first_word = strtok(cleaned, " \t");
    char *second_word = strtok(NULL, " \t");

    // Krok 3: Kontrola prázdného vstupu
    if (first_word == NULL) {
        return cmd; // Vracíme valid = 0
    }

    // Krok 4: Zpracování jednoslovného příkazu
    if (second_word == NULL) {
        // Varianta A: Hráč zadal směr -> doplníme sloveso "go"
        if (is_in_list(first_word, DIRECTIONS)) {
            strcpy(cmd.verb, "go");
            strcpy(cmd.object, first_word);
            cmd.valid = 1;
        }
        // Varianta B: Hráč zadal platný jednoslovný příkaz
        else if (is_in_list(first_word, SINGLE_VERBS)) {
            strcpy(cmd.verb, first_word);
            cmd.valid = 1;
        }
        return cmd;
    }

    // Krok 5: Zpracování dvouslovného příkazu
    // Varianta A: Pohyb ve tvaru "go" + platný směr
    if (strcmp(first_word, "go") == 0 && is_in_list(second_word, DIRECTIONS)) {
        strcpy(cmd.verb, "go");
        strcpy(cmd.object, second_word);
        cmd.valid = 1;
    }
    // Varianta B: Práce s předmětem ve tvaru sloveso + předmět
    else if (is_in_list(first_word, OBJECT_VERBS)) {
        strcpy(cmd.verb, first_word);
        strncpy(cmd.object, second_word, sizeof(cmd.object) - 1);
        cmd.object[sizeof(cmd.object) - 1] = '\0';
        cmd.valid = 1;
    }

    // Pokud se nenašla žádná platná kombinace, vrací se cmd s valid = 0
    return cmd;
}
