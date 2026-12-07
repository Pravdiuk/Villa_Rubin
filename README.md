# Vila Rubín – textová hra v C++

Textová adventura v C++ pro předmět Základy objektového návrhu (MENDELU, PEF). Hráč je pojišťovací vyšetřovatel, který se dostane do odlehlé vily, zjistí, co se stalo s majitelkou a personálem, a sepíše zprávu pro pojišťovnu.

Projekt je postavený na objektovém návrhu. Nejde o počet řádků, ale o to, aby byla funkcionalita rozdělena do tříd, které mají jasnou odpovědnost.

---

## 1. Spuštění

Požadavky: C++20, CMake 3.26 nebo novější, kompilátor s podporou C++20.

```bash
cmake -S . -B build
cmake --build build
./build/vila_rubin
```

Ve Windows s CLionem stačí otevřít `CMakeLists.txt` a spustit cíl `vila_rubin`.

---

## 2. Stav projektu

| Část | Odpovědná osoba | Stav |
|---|---|---|
| A – svět a lokace (`Location`, `World`) | Osoba A | rozpracováno |
| B – hlavní smyčka, parser (`GameLoop`, `CommandParser`) | Osoba B | rozpracováno |
| C – pohyb hráče (`Player`, `Direction`) | Osoba C | rozpracováno |
| Předměty a inventář (`Item`, `Inventory`) | domluvit | zatím neplánováno |
| Deník (`Journal`) | domluvit | zatím neplánováno |
| NPC a dialogy (`NPC`) | domluvit | zatím neplánováno |
| Stav hry a konce (`GameState`) | domluvit | zatím neplánováno |

První obhajoba vyžaduje části A, B a C. Druhá obhajoba doplňuje zbytek.

---

## 3. Struktura složek

```
vila-rubin/
├── CMakeLists.txt
├── README.md
├── include/              hlavičky (.h)
│   ├── Direction.h
│   ├── Location.h
│   ├── World.h
│   ├── Player.h
│   ├── CommandParser.h
│   └── GameLoop.h
├── src/                  implementace (.cpp)
│   ├── main.cpp
│   ├── Location.cpp
│   ├── World.cpp
│   ├── Player.cpp
│   ├── CommandParser.cpp
│   └── GameLoop.cpp
└── tests/                ručně psané testovací scénáře
    └── scenare.txt
```

Pravidlo: jedna třída na jeden soubor. Hlavička `.h` obsahuje deklaraci, `.cpp` obsahuje definici.

---

## 4. Konvence projektu

Tyto pravidla platí pro všechny. Odchylky domluvte s týmem a zapište sem.

| Oblast | Pravidlo | Příklad |
|---|---|---|
| Názvy tříd | PascalCase | `CommandParser` |
| Názvy metod | camelCase, silné sloveso | `findLocation`, `moveTo` |
| Atributy objektu | prefix `m_` | `m_currentLocation` |
| Statické atributy | prefix `s_` (zatím se nepoužívají) | – |
| Parametry | bez prefixu | `direction` |
| Gettery | `const`, bez prefixu `get` | `name() const` |
| Metody, které nic nemění | vždy `const` | `exit(Direction) const` |
| Hlavičky | ochrana `#ifndef` / `#define` / `#endif` | viz níže |
| Jmenné prostory | **žádný `using namespace` v hlavičce** | `std::string` |
| Přístup k vektoru | vždy `.at(i)`, nikdy `[i]` | `m_locations.at(0)` |
| Konstruktor | nastaví všechny atributy a kontroluje vstup | viz `Location` |
| Délka metody | nejvýš několik desítek řádků | – |

Ochrana hlavičky:

```cpp
#ifndef VILA_RUBIN_LOCATION_H
#define VILA_RUBIN_LOCATION_H
// ...
#endif // VILA_RUBIN_LOCATION_H
```

---

## 5. Architektura

Projekt je rozdělen do čtyř vrstev. Každá vrstva komunikuje jen s tou sousední.

| Vrstva | Třídy | Co dělá | Co nedělá |
|---|---|---|---|
| Vstup a výstup | `GameLoop`, `CommandParser` | čte text, vypisuje zprávy, řídí smyčku | nezná pravidla světa |
| Herní logika | `Player` | pohyb, stav hráče | nevypisuje na obrazovku |
| Data světa | `World`, `Location`, `Direction` | uchovává lokace a jejich propojení | nerozhoduje, kdy se má popis vypsat |
| Předměty a stav (později) | `Item`, `Inventory`, `Journal`, `NPC`, `GameState` | držení předmětů, indicie, flagy | nečte vstup |

**Pravidlo:** třída, která počítá, nevypisuje. Třída, která vypisuje, nepočítá.

---

## 6. Vlastnictví objektů (kdo koho vytváří a maže)

Tohle je nejdůležitější část pro spojení částí dohromady. Každý ukazatel musí mít jasného vlastníka.

| Vztah | Typ | Vlastník | Kdo maže |
|---|---|---|---|
| `GameLoop` → `World` | kompozice | `GameLoop` | `GameLoop` v destruktoru |
| `GameLoop` → `Player` | kompozice | `GameLoop` | `GameLoop` v destruktoru |
| `World` → `Location` | kompozice | `World` | `World` v destruktoru |
| `Location` → `Location` (východy) | asociace | nikdo (ukazuje) | nikdo |
| `Player` → `Location` (aktuální) | asociace | nikdo (ukazuje) | nikdo |
| `CommandParser` → výsledek | hodnota (`ParsedCommand`) | volající | nic k mazání |

**Pravidlo:** kdo vytvořil přes `new`, ten smaže přes `delete`. Kdo jen ukazuje, nemaže nic.

---

## 7. Výčtové typy a přepravky

### `Direction` (`include/Direction.h`)

```cpp
enum class Direction { North, South, East, West };
```

Používá se pro východy i pro pohyb. Rozhodnutí: enum místo textu, aby překlep ve směru neprošel až do běhu.

### `ParsedCommand` (struct v `include/CommandParser.h`)

```cpp
enum class CommandType { Move, Look, Help, Quit, Unknown };

struct ParsedCommand {
    CommandType type = CommandType::Unknown;
    Direction direction = Direction::North; // platné jen pro Move
};
```

Přepravka: nese hodnoty z parseru do smyčky. Nemá vlastní pravidla, pravidla hlídá příjemce.

---

## 8. Třídy – část A (svět)

### `Location` (`include/Location.h`, `src/Location.cpp`)

Jedna místnost vily. Zná své jméno, popis a sousední místnosti.

**Atributy**

| Název | Typ | Význam |
|---|---|---|
| `m_name` | `std::string` | jméno místnosti, nikdy prázdné |
| `m_description` | `std::string` | popis, který se vypíše při pohledu |
| `m_exits` | `std::array<Location*, 4>` | sousední místnosti, index podle `Direction`; `nullptr` = žádný východ |

**Konstruktor**

```cpp
Location(std::string name, std::string description);
```

- Pokud je `name` prázdné, nastaví `"neznamy"` a vypíše chybu na `std::cerr`.
- Všechny východy nastaví na `nullptr`.

**Metody**

| Metoda | Návrat | Co dělá |
|---|---|---|
| `std::string name() const` | jméno | vrátí `m_name` |
| `std::string description() const` | popis | vrátí `m_description` |
| `void connect(Direction dir, Location* target)` | – | nastaví východ ve směru `dir`; `target == nullptr` odmítne s chybou |
| `Location* exit(Direction dir) const` | ukazatel nebo `nullptr` | vrátí sousední místnost ve směru `dir` |

**Poznámka:** `Location` nikdy nevytváří ani nemaže sousední místnosti. Pouze je ukazuje.

### `World` (`include/World.h`, `src/World.cpp`)

Celý svět. Vytváří všechny lokace a stará se o jejich úklid.

**Atributy**

| Název | Typ | Význam |
|---|---|---|
| `m_locations` | `std::vector<Location*>` | všechny lokace světa, vlastněné světem |
| `m_startIndex` | `int` | index startovní lokace ve vektoru |

**Konstruktor a destruktor**

```cpp
World();
~World();
```

- Konstruktor nevytváří lokace. Lokace vznikají v `loadMap()`.
- Destruktor projde `m_locations` přes `.at(i)` a smaže každou lokaci.

**Metody**

| Metoda | Návrat | Co dělá |
|---|---|---|
| `void loadMap()` | – | vytvoří lokace přes `new`, propojí je přes `connect` a nastaví start |
| `Location* startLocation() const` | ukazatel | vrátí startovní lokaci |
| `Location* findLocation(const std::string& name) const` | ukazatel nebo `nullptr` | vyhledá lokaci podle jména |
| `int locationCount() const` | počet | vrátí počet lokací |

**Poznámka:** `World` zatím neobsahuje `m_items` ani další stav. Ty přijdou ve druhé části.

---

## 9. Třídy – část B (vstup a smyčka)

### `CommandParser` (`include/CommandParser.h`, `src/CommandParser.cpp`)

Převádí text od uživatele na `ParsedCommand`. Nic nevykonává.

**Metody**

| Metoda | Návrat | Co dělá |
|---|---|---|
| `ParsedCommand parse(const std::string& line) const` | přepravka | rozpozná příkaz a směr |

**Rozpoznávané vstupy (první část)**

| Vstup | `CommandType` | `direction` |
|---|---|---|
| `jdi sever`, `jdi jih`, `jdi vychod`, `jdi zapad` | `Move` | `North`, `South`, `East`, `West` |
| `rozhledni se` | `Look` | – |
| `napoveda` | `Help` | – |
| `konec` | `Quit` | – |
| cokoli jiného | `Unknown` | – |

Pozor: `jdi` bez směru nebo se směrem, který neznáme, je `Unknown`. Chybu vypíše `GameLoop`.

### `GameLoop` (`include/GameLoop.h`, `src/GameLoop.cpp`)

Hlavní smyčka. Vlastní svět i hráče a řídí, co se děje.

**Atributy**

| Název | Typ | Význam |
|---|---|---|
| `m_world` | `World*` | svět, vlastněný smyčkou |
| `m_player` | `Player*` | hráč, vlastněný smyčkou |
| `m_parser` | `CommandParser` | parser (hodnota, žádný ukazatel) |
| `m_running` | `bool` | `false` po příkazu `konec` |

**Konstruktor a destruktor**

```cpp
GameLoop();
~GameLoop();
```

- Konstruktor vytvoří `World`, zavolá `loadMap()` a vytvoří `Player` se startovní lokací.
- Destruktor smaže `m_player` a `m_world`.

**Metody**

| Metoda | Návrat | Co dělá |
|---|---|---|
| `void run()` | – | smyčka: vypíše menu, přečte řádek, zavolá `handle`, dokud `m_running` |
| `void showMenu() const` | – | vypíše seznam příkazů a aktuální lokaci |
| `void handle(const ParsedCommand& command)` | – | podle `command.type` zavolá odpovídající akci |
| `void printLocation() const` | – | vypíše jméno a popis aktuální lokace |

**Chování `handle`**

- `Move`: zavolá `m_player->move(direction)`. Pokud vrátí `false`, vypíše „Tudy nejde.“. Jinak vypíše `printLocation()`.
- `Look`: zavolá `printLocation()`.
- `Help`: zavolá `showMenu()`.
- `Quit`: nastaví `m_running = false`.
- `Unknown`: vypíše „Nerozumím.“.

---

## 10. Třídy – část C (pohyb)

### `Player` (`include/Player.h`, `src/Player.cpp`)

Hráč. Ví, kde je, a umí se přesunout.

**Atributy**

| Název | Typ | Význam |
|---|---|---|
| `m_currentLocation` | `Location*` | aktuální lokace; asociace, hráč ji nevlastní |

**Konstruktor a destruktor**

```cpp
explicit Player(Location* start);
~Player() = default;
```

- Konstruktor kontroluje `start != nullptr`. Pokud je `nullptr`, vypíše chybu a nastaví hráče na `nullptr` (v první části se to neměnit).
- Destruktor nic nemaže, protože lokace nevlastní.

**Metody**

| Metoda | Návrat | Co dělá |
|---|---|---|
| `Location* currentLocation() const` | ukazatel | vrátí aktuální lokaci |
| `bool move(Direction dir)` | `true`/`false` | najde východ ve směru `dir`. Pokud existuje, přesune hráče a vrátí `true`. Jinak nic nemění a vrátí `false` |

**Poznámka:** `move` nic nevypisuje. Výpis dělá `GameLoop`.

---

## 11. Rozhraní mezi částmi (smlouva)

Tuto sekci nikdo nemění bez domluvy všech tří částí. Změna podpisu se vždy oznámí do týmu.

| Od koho | Komu | Podpis | Použití |
|---|---|---|---|
| A (`World`) | B (`GameLoop`) | `Location* startLocation() const` | vytvoření hráče |
| A (`World`) | B (`GameLoop`) | `void loadMap()` | načtení světa |
| A (`Location`) | C (`Player`) | `Location* exit(Direction) const` | hledání východu |
| A (`Location`) | B (`GameLoop`) | `std::string name() const`, `std::string description() const` | výpis |
| B (`CommandParser`) | B (`GameLoop`) | `ParsedCommand parse(const std::string&) const` | zpracování vstupu |
| C (`Player`) | B (`GameLoop`) | `bool move(Direction)`, `Location* currentLocation() const` | pohyb a výpis |

---

## 12. Plánovaná rozšíření (druhá část)

Tyto třídy zatím nejsou napsané. Názvy jsou domluvené, podpisy se doplní po první obhajobě.

| Třída | Účel | Vztah k ostatním |
|---|---|---|
| `Item` | základní třída předmětu, virtuální `use()` | dědičnost: `Key`, `Lamp` |
| `Inventory` | seznam předmětů hráče | agregace: `vector<Item*>`, předměty vlastní svět |
| `Journal` | deník s indiciemi | kompozice: `vector<JournalEntry>` (struct) |
| `JournalEntry` | jeden záznam deníku (struct) | hodnota |
| `NPC` | postava s dialogem, volby závisí na stavu | asociace s `GameState` |
| `GameState` | flagy (co hráč našel, co odemkl) | předává se parametrem, ne `static` |
| `Command` | abstraktní příkaz s virtuální `execute` | potomci `MoveCommand`, `TakeCommand`, … |

Příkazy se přepíší z `ParsedCommand` na polymorfní `Command` až po přednášce o dědičnosti a polymorfismu.

---

## 13. Sestavení

Příklad `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.26)
project(vila_rubin)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(vila_rubin
    src/main.cpp
    src/Location.cpp
    src/World.cpp
    src/Player.cpp
    src/CommandParser.cpp
    src/GameLoop.cpp
)

target_include_directories(vila_rubin PRIVATE include)
```

Při přidání nového souboru doplňte `CMakeLists.txt` i tento seznam.

---

## 14. Testování

Testy jsou zatím ručně. Hráč projde scénář a zkontroluje výstup.

Scénář 1 – pohyb:

| Krok | Vstup | Očekávaný výstup |
|---|---|---|
| 1 | (spuštění) | popis startovní lokace a menu |
| 2 | `jdi sever` | popis severní lokace, pokud existuje východ |
| 3 | `jdi jih` ze severní lokace, kde jih není | `Tudy nejde.` |
| 4 | `napoveda` | seznam příkazů |
| 5 | `neco` | `Nerozumím.` |
| 6 | `konec` | program skončí |

Scénář 2 – úklid paměti:

| Krok | Akce | Ověření |
|---|---|---|
| 1 | spuštění a ukončení přes `konec` | žádné chyby při destrukci |

Až budou části spojené, přidejte sem další scénáře a jejich výsledky.

---

## 15. Práce v gitu

- Každý člen commituje jen do svých souborů, nebo do souborů, které si předem domluvil.
- Zpráva commitu popisuje změnu: `Location: přidán connect s kontrolou nullptr`, ne `update`.
- Změna rozhraní (podpisu metody z sekce 11) je vždy samostatný commit a zmíněná v týmovém chatu.
- Před každou obhajobou se větev musí zkompilovat a `main` musí fungovat.

---

## 16. Znám problémy a otevřené otázky

- [ ] Jak se zachází s neplatným směrem v `CommandParser`, pokud uživatel napíše `jdi nahoru`?
- [ ] Má `Player` konstruktor s `nullptr` skončit výjimkou, nebo jen chybou na `cerr`? Rozhodnout na cvičení.
- [ ] Kde se načítá mapa: pevně v kódu v `loadMap()`, nebo ze souboru? Pro první obhajobu stačí pevně v kódu.
- [ ] Kdo vypíše chybu, když `World::findLocation` nic nenajde? Navrhuje se `GameLoop`.

---

## 17. Autoři

| Část | Osoba |
|---|---|
| A – svět | doplnit |
| B – smyčka a parser | doplnit |
| C – pohyb | doplnit |
