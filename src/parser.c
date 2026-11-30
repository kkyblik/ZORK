#include "parser.h"
#include <ctype.h>
#include <string.h>

// 1. SEZNAMY POVOLENÝCH PŘÍKAZŮ

// Pohyb po letišti
static const char *DIRECTIONS[] = {"north", "south", "east", "west", NULL};

// Jednoslovné příkazy
static const char *SINGLE_VERBS[] = {"look", "inventory", "save", "restore", "help", "quit", NULL};

// Dvouslovné příkazy (hráč musí napsat sloveso + konkrétní předmět)
static const char *OBJECT_VERBS[] = {"take", "drop", "use", "open", "read", NULL};


// 2. POMOCNÉ FUNKCE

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
static int clean_string(const char *src, char *dest, size_t max_len) {
    size_t j = 0;
    for (size_t i = 0; src[i] != '\0'; i++) {
        if (src[i] == '\n' || src[i] == '\r') {
            continue; // Přeskočíme znak nového řádku
        }
        if (j >= max_len - 1) {
            dest[j] = '\0';
            return 0;
        }
        dest[j++] = (char)tolower((unsigned char)src[i]);
    }
    dest[j] = '\0'; // Ukončíme čistý text povinnou nulou
    return 1;
}

static int is_valid_object(const char *word) {
    if (*word == '\0') {
        return 0;
    }

    int has_letter = 0;
    for (const unsigned char *p = (const unsigned char *)word; *p != '\0'; p++) {
        if (*p > 0x7f || !isalnum(*p)) {
            return 0;
        }
        if (isalpha(*p)) {
            has_letter = 1;
        }
    }
    return has_letter;
}


// 3. HLAVNÍ FUNKCE PARSERU

/**
 * Rozebere vstupní řádek od uživatele (raw_input) na sloveso a objekt.
 * Vrací vyplněnou strukturu Command (s valid = 1 pro platný příkaz, nebo valid = 0 pro chybu).
 */
Command parse_input(const char *raw_input) {
    // Připravíme prázdnou strukturu Command
    Command cmd;
    strcpy(cmd.verb, "");
    strcpy(cmd.object, "");
    cmd.valid = 0;

    if (raw_input == NULL) {
        return cmd;
    }

    // Krok 1: Očistíme vstup (zmenšíme písmena a odstraníme odentrování)
    char cleaned[32];
    if (!clean_string(raw_input, cleaned, sizeof(cleaned))) {
        return cmd;
    }

    // Krok 2: Rozdělíme vyčištěný text podle mezer na jednotlivá slova
    char *first_word = strtok(cleaned, " \t");
    char *second_word = strtok(NULL, " \t");
    char *third_word = strtok(NULL, " \t");

    // Krok 3: Kontrola prázdného vstupu
    if (first_word == NULL) {
        return cmd; // Vracíme valid = 0
    }

    if (third_word != NULL) {
        return cmd;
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

    if (strlen(second_word) >= sizeof(cmd.object) || !is_valid_object(second_word)) {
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
        strcpy(cmd.object, second_word);
        cmd.valid = 1;
    }

    // Pokud se nenašla žádná platná kombinace, vrací se cmd s valid = 0
    return cmd;
}
