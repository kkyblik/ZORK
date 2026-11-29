# ZORK by team 2 – Ztracený na letišti

## 1. O hře a cíl
Hráč se nachází v odletové hale mezinárodního letiště těsně před odletem. V omezeném časovém limitu musí prozkoumat jednotlivé části terminálu, posbírat klíčové předměty a včas projít přes bezpečnostní kontrolu až k odletové bráně.

## 2. Tým a rozdělení rolí

**Vstup uživatele** | `src/parser.h`, `src/parser.c`, `README.md` | Justýna

**Mapa a pohyb** | `main.c` | Josef

**Inventář a předměty** | Filip

**Časový limit a testování** | Saša

## 4. Struktura repozitáře

    ZORK/
    ├── README.md               # Hlavní dokumentace projektu
    ├── (( CMakeLists.txt          # Konfigurace překladu a testů )) UDELAT
    ├── main.c                  # Vstupní bod programu a hlavní herní smyčka
    ├── src/                    # Zdrojové a hlavičkové soubory hry
    |      ├── parser.h / .c    # Zpracování a validace textových příkazů
    |      ├──                  # Pohyb hráče
    |      ├──                  # Práce s předměty a inventáře
    |      ├──                  # Časový limit do odletu 
    ├── tests/                  # Jednotkové unit testy
           ├──
           ├──
           ├──
           ├──
    └── docs/                   # Schéma mapy
           ├──

## 5. Přehled herních příkazů

## 6. Kompilace a testování

### Kompilace
* **Pomocí `gcc`:**

     gcc -std=c11 -Wall -Wextra main.c src/parser.c -o zork
  
     ./zork

 ---- Po doplnění  se k příkazu přidají i další soubory `src/... .c`, `src/... .c` a `src/... .c` ----

* **Automatizovaný překlad (CMake):**
 ----po vytvoření CMakeLists.txt----

### Testování
* **Jednotkové testy (Unit testy):** Každý modul bude testován samostatně pomocí standardní knihovny `<assert.h>`.
* **Celé hry:** 
  ----- DOPLNIME`----
