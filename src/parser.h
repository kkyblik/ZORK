#ifndef PARSER_H
#define PARSER_H

// Struktura pro zadaný příkaz od hráče, kterou vracíme zbytku hry
typedef struct {
    char verb[12];   // Sloveso např. "go", "take", "look", "save", "quit"
    char object[12]; // Cíl akce – směr nebo předmět např. "north", "passport"
    int valid;       // Kontrola platnosti: 1 = příkaz je v pořádku, 0 = chyba / neznámý příkaz
} Command;

/**
 * Hlavní funkce modulu parser.
 * Vezme surový text z klávesnice (raw_input), očistí ho, rozdělí na sloveso
 * a předmět, ověří proti seznamu povolených příkazů a vrátí strukturu Command.
 */
Command parse_input(const char *raw_input);

#endif
