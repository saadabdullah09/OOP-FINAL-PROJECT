# THE LOCKER HEIST

**A Detective Game backed by Principles of OOP**
CL1004 - Object Oriented Programming, Fall 2026, FAST-NUCES Faisalabad-Chiniot Campus (Section CS/SE 3-A/D)

## Introduction

The Locker Heist is a single-player, menu-driven, console detective game written in C++. A locker hidden behind a bookshelf in the Study Room of a wealthy business owner's cottage was robbed during a party. You are the private detective hired by the owner's PA. You visit 7 locations and interview 8 people (the victim and 7 suspects). Every location and every person gives one letter and its position on a virtual Scrabble board. When the two rows are filled you type the two words (7 and 8 letters). Together they point to the culprit's role, and you must accuse the right person before your credibility or turns run out.

## Team Members

| Name | Roll Number | 
|------|-------------|
| [Haris] | [25F-0101] | 
| [Saad] | [25F-0009] | 

## Features

- Main menu: New Game, Leader/Score Board, About, Rules, Exit. New Game can be chosen as many times as you like.
- Random culprit among 7 suspects every new game; Word 1 comes from the 7 locations, Word 2 from the 8 characters.
- Visit a location / interview a person. Repeating one asks for confirmation, shows the letter again, and counts as a wrong step (-5).
- Credibility rules: Victim >= 80, Child >= 75, Partners >= 50, PA >= 35, House Help (Cook, Guard, Servant) any time.
- Scrabble board and tile racks (viewing the board is free, no turn).
- Form a Word: a row must be full; wrong word = -10 credibility and a turn; you may try again. Both words solved reveals the culprit.
- Accuse a Suspect: correct = WIN, wrong = -5 credibility and a turn. The victim can never be accused.
- LOSE when turns reach the maximum or credibility reaches 0. Max turns, starting credibility and penalties come from `rules.txt` (defaults if missing/corrupt).
- Persistent Leader/Score Board in `leader/scoreBoard.txt` (records are appended, never overwritten).
- Custom exceptions caught in `main()`, deep copies everywhere, no memory leaks (tested with AddressSanitizer/LeakSanitizer).

## OOP Concepts Used

| Concept | Where |
|---|---|
| 3-file structure, struct, enum | `heist.h`, `heist.cpp`, `main.cpp`; `Tile`, `Clue`, `Location`; `GameState`, `MenuChoice`, `WordRow` |
| Inheritance (single, multi-level, multiple, virtual) | `Character` -> `Victim`, `Suspect`, `Detective`; `Suspect` -> `BusinessRelations`, `HouseHelp`, `CloseRelations` -> `PA` |
| Diamond problem | `PA` inherits `BusinessRelations` and `CloseRelations`, both `virtual public Suspect` |
| Abstraction / polymorphism | `Character::display()` is pure virtual; virtual destructor; `getRequiredCredibility()`, `isSuspect()` are virtual |
| Encapsulation, static/const | private data + getters; `static const` limits and defaults |
| Dynamic memory, deep copy | `CharacterManager` (raw arrays), copy constructors / `operator=` in `Cottage`, `Scrabble`, `TileRack`, `DynamicArray<T>` |
| Templates | `DynamicArray<T>` used by `Cottage`, `Scrabble`, `TileRack` (original raw DMA code kept in comments) |
| File handling | `clue.txt`, `locations.txt`, `characters.txt`, `rules.txt`, `about.txt`, `leader/scoreBoard.txt` |
| Exception handling | `GameException` and 9 derived classes, caught in `main()` |
| Composition / aggregation / association | `GameEngine` owns `Detective`, `Cottage`, `Scrabble`, 2 x `TileRack` (composition); `Cottage` holds a `Location` array (aggregation); `GameEngine` -> `ScoreBoard` (association) |
| Operator overloading, friends | `==` for `Tile`/`Clue`; `TileRack::operator+`; `<<` and `>>` for `Tile`, `Character`, `Location`, `Scrabble`; `GameEngine` is a friend class of `Character` |
| Singleton | `GameEngine::getInstance()`, private constructor, `startNewGame()` resets it |

## Project File Structure

```
OOP-FINAL-PROJECT/
|-- README.md
|-- docs/                      class diagram (PNG, SVG, draw.io, PlantUML), screenshots, report
|-- My Project/
    |-- My Project.slnx
    |-- My Project/
        |-- main.cpp           driver: menus, exception handling
        |-- heist.h            declarations, DynamicArray<T> template
        |-- heist.cpp          all class implementations
        |-- about.txt  rules.txt  clue.txt  locations.txt  characters.txt
        |-- leader/scoreBoard.txt
```

## Build and Run

The data files are opened with relative paths, so **run the program from the folder that contains them** (`My Project/My Project`).

- **Visual Studio:** open `My Project/My Project.slnx`, build, and make sure the working directory is the project folder (Project Properties > Debugging > Working Directory = `$(ProjectDir)`).
- **g++ (Linux/macOS/MinGW):**
  ```
  cd "My Project/My Project"
  g++ -std=c++17 -Wall -Wextra -pedantic main.cpp heist.cpp -o heist
  ./heist            # optional: ./heist 42 repeats the same random culprit (handy for testing)
  ```

## Data Files

| File | Format |
|---|---|
| `clue.txt` | `Culprit_Role\|Word_1\|Word_2` (7 profiles) |
| `locations.txt` | `Place\|W1Pos\|Cook\|Guard\|Servant\|Partner_1\|Partner_2\|PA\|Child` (7 rows) |
| `characters.txt` | `Name\|Role\|Nationality\|W2Pos\|Cook\|Guard\|Servant\|Partner_1\|Partner_2\|PA\|Child\|isCulprit` (8 rows) |
| `rules.txt` | `Max_Turns`, `Starting_Credibility`, `Every_Wrong_Turn`, `Every_Wrong_Word`, win/lose text. Spaces such as `Max Turns = 25` and `- 05` are accepted |
| `about.txt` | free text shown by About (fill in team names here) |
| `leader/scoreBoard.txt` | `Detective\|Result\|Credibility\|Turns_Left\|Culprit\|Date` (date is DD-MM-YY, turns left has two digits) |

The files start with a blank line; the parser skips blank lines. The partner column headings were renamed from `P1`/`P2` to `Partner_1`/`Partner_2`.

## Design Decisions (interpretations of the manual)

- A **wrong step** (-5 credibility and a turn) is: searching/interviewing something already done, an interview refused for low credibility, or a wrong accusation.
- Choosing a row that is not complete, an already solved word, backing out of a menu, answering N, or invalid input costs **no turn**.
- Accusation is allowed at any time (the manual does not require solving the words first). Wrong guesses cost -5 and a turn.
- Quitting a game (menu option 6) does not write a score record; only WIN and LOSE do.
- Racks keep tiles in board order, so `word1Rack + word2Rack` reads like `LOOTERS HERITAGE`.

## Known Limitations

1. Console only, no colours or graphics; screen clearing uses `system("cls"/"clear")`.
2. Data files must be in the working directory; there is no path configuration.
3. Accusing without solving the words is allowed, so a lucky player can skip the puzzle (it costs credibility and turns).
4. Character names are fixed in `characters.txt`; `operator>>` for `Character` exists but no menu uses it.
5. Detective names cannot contain spaces or `|`; there is no duplicate-name check on the score board.
