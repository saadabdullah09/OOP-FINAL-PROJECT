#ifndef HEIST_H
#define HEIST_H

#include<iostream>
#include<string>
#include<fstream>
using namespace std;

// ===============================================================
// PHASE 1 - FOUNDATION: structs and enums
// ===============================================================

// Stores a single letter tile on the Scrabble board
struct Tile
{
    char tileLetter;
    bool filled;
};

// Tells us which of the two words (rows) a letter belongs to
enum class WordRow
{
    Word1,
    Word2
};

// A clue carries one letter and its board position from a location or a character to the board
struct Clue
{
    char clueLetter;
    int cluePosition;
    WordRow clueRow;
};

// Stores information about each cottage location
struct Location
{
    string locName;
    char letterClueLoc;
    int boardPosLoc;
    WordRow locRow;
    bool locSearchFlag;
};

// Represents the current state of the game
enum class GameState
{
    Menu,
    Playing,
    Won,
    Lost,
    Exit
};

// Represents the main menu choices
enum class MenuChoice
{
    NewGame = 1,
    LeaderScoreBoard,
    About,
    Rules,
    Exit
};

// ===============================================================
// EXCEPTIONS (written early, in Phase 2 - 4, because file reading, the board and the
// rack need them. They belong to Module 7 / Phase 8 of the roadmap, where they get
// polished later.)
// Every error in the game is a GameException so main() can catch them all in one place.
// ===============================================================
class GameException
{
private:
    string message;

public:
    GameException(string text);
    virtual ~GameException();
    string getMessage();
};

// Thrown when a text file is missing, empty or has bad data in it
class FileException : public GameException
{
public:
    FileException(string text);
};

// Thrown when a board position, rack position or menu index is out of range
class InvalidPositionException : public GameException
{
public:
    InvalidPositionException(string text);
};

// Thrown when we try to place a letter on a slot that already has one
class SlotFilledException : public GameException
{
public:
    SlotFilledException(string text);
};

// Thrown when a row on the Scrabble board is already completely filled
class WordCompleteException : public GameException
{
public:
    WordCompleteException(string text);
};

// Thrown when we try to add a tile to a rack that has no space left
class RackFullException : public GameException
{
public:
    RackFullException(string text);
};

// Thrown when we try to remove a tile from an empty rack
class RackEmptyException : public GameException
{
public:
    RackEmptyException(string text);
};

// ===============================================================
// Small helper functions that are used by many classes
// ===============================================================

// PHASE 2 - reading the text files
bool readDataLine(ifstream& file, string& line);
string getField(string line, int fieldNumber);
int textToNumber(string text);
string replaceUnderscores(string text);
void loadClueProfile(int column, string& role, string& word1, string& word2);

// PHASE 5 - keyboard input for the game menus
string getRowName(WordRow row);
string readLine();
int readNumber();
bool askYesNo(string question);
string readDetectiveName();

// PHASE 1 - main menu
void displayMainMenu();

// ===============================================================
// PHASE 1 - Cottage (dynamic array, deep copy)
// Reading locations.txt and the clue/search functions were added in Phase 3 and 5.
// ===============================================================

// The cottage holds the seven locations. Each one gives a letter for Word 1.
class Cottage
{
private:
    static const int TOTAL_LOCATIONS = 7;
    Location* locations;
    int totalLocations;

    void loadFromFile(int culpritColumn);
    void checkIndex(int index);

public:
    Cottage(int culpritColumn);
    Cottage(const Cottage& other);
    Cottage& operator=(const Cottage& other);
    ~Cottage();

    int getLocationCount();
    string getLocationName(int index);
    bool isSearched(int index);
    Clue getLocationClue(int index);
    void displayLocations();
    Clue searchLocation(int index);
};

// ===============================================================
// PHASE 1 - Character hierarchy (abstract base, diamond inheritance for PA)
// ===============================================================
class Character
{
protected:
    string characterName;
    string characterRole;
    string nationality;
    bool isCulprit;

public:
    Character(string name, string role, string nationality, bool culprit);
    virtual void display() = 0;
    string getName();
    string getRole();
    bool getCulprit();
    void setCulprit(bool culprit);

    // PHASE 2 - added for the character manager (credibility rules and Word 2 letters).
    // These have a default version here and the classes that need them override them.
    virtual int getRequiredCredibility();
    virtual void setWord2Clue(char letter, int position);
    virtual Clue getClue();
    virtual ~Character();
};

class Victim : public Character
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Victim(string name, string nationality);
    void display() override;
    int getRequiredCredibility() override;
    void setWord2Clue(char letter, int position) override;
    Clue getClue() override;
};

class Suspect : public Character
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Suspect(string name, string role, string nationality, bool culprit);
    void display() override;
    void setWord2Clue(char letter, int position) override;
    Clue getClue() override;
};

class Detective : public Character
{
private:
    // PHASE 5 - credibility and turns are tracked here during the game
    int credibility;
    int turns;

public:
    Detective(string name, string nationality, int startingCredibility);
    void display() override;

    int getCredibility();
    int getTurns();
    void reduceCredibility(int amount);
    void addTurn();
};

// These groups separate the suspects according to their connection to the victim.
class BusinessRelations : virtual public Suspect
{
public:
    BusinessRelations(string name, string role, string nationality, bool culprit);
    void display() override;
    int getRequiredCredibility() override;
};

class HouseHelp : public Suspect
{
public:
    HouseHelp(string name, string role, string nationality, bool culprit);
    void display() override;
};

class CloseRelations : virtual public Suspect
{
public:
    CloseRelations(string name, string role, string nationality, bool culprit);
    void display() override;
    int getRequiredCredibility() override;
};

// The PA is connected to both the business and personal sides of the victim.
class PA : public BusinessRelations, public CloseRelations
{
public:
    PA(string name, string nationality, bool culprit);
    void display() override;
    int getRequiredCredibility() override;
};

// ===============================================================
// PHASE 2 - CharacterManager
// ===============================================================

// Reads characters.txt, creates all eight people and keeps track of who has been interviewed.
class CharacterManager
{
private:
    static const int TOTAL_CHARACTERS = 8;
    static const int SUSPECT_COUNT = 7;

    Character** characters;
    bool* interviewed;
    int totalCharacters;
    int culpritColumn;
    int culpritCharacter;

    void loadCharacters();
    Character* createCharacter(string name, string role, string nationality);
    void freeMemory();
    void checkIndex(int index);

    // Copying a manager is not allowed, so these two are private and never written.
    // A copy would only copy the Character pointers, and then two managers would
    // try to delete the same objects.
    CharacterManager(const CharacterManager& other);
    CharacterManager& operator=(const CharacterManager& other);

public:
    CharacterManager();
    ~CharacterManager();

    int getTotal();
    string getName(int index);
    string getRole(int index);
    bool isInterviewed(int index);
    int getRequiredCredibility(int index);
    Clue getClue(int index);
    Clue interview(int index);
    int getCulpritColumn();
    string getCulpritName();
    string getCulpritRole();
    void displayMenu();
};

// ===============================================================
// PHASE 3 - Scrabble board
// ===============================================================

// The Scrabble board has two rows: 7 slots for Word 1 and 8 slots for Word 2.
class Scrabble
{
private:
    Tile** board;
    string targetWord1;
    string targetWord2;

    int getRowNumber(WordRow row);
    int getRowLength(WordRow row);

public:
    static const int WORD1_LENGTH = 7;
    static const int WORD2_LENGTH = 8;

    Scrabble(int culpritColumn);
    Scrabble(const Scrabble& other);
    Scrabble& operator=(const Scrabble& other);
    ~Scrabble();

    void placeLetter(Clue clue);
    bool isRowComplete(WordRow row);
    string getTargetWord(WordRow row);   // not used yet, it will be needed in Phase 6 (checking typed words)
    void display();
};

// ===============================================================
// PHASE 4 - TileRack
// ===============================================================

// A rack keeps the tiles the detective has collected, along with their board positions.
class TileRack
{
private:
    Tile* tiles;
    int* positions;
    int capacity;
    int count;

public:
    TileRack(int size);
    TileRack(const TileRack& other);
    TileRack& operator=(const TileRack& other);
    ~TileRack();

    void addTile(char letter, int position);
    void removeTile(int position);
    int getCount();
    bool isFull();
    bool isEmpty();
    void display();
};

// ===============================================================
// PHASE 5 - Game mechanics (GameRules and GameEngine)
// GameRules only loads the numbers for now. Showing the rules text is Phase 7.
// ===============================================================

// Loads the numbers from rules.txt. If the file is missing we use the default values.
class GameRules
{
private:
    int maxTurns;
    int startingCredibility;
    int wrongTurnPenalty;
    int wrongWordPenalty;

public:
    static const int DEFAULT_MAX_TURNS = 25;
    static const int DEFAULT_CREDIBILITY = 100;
    static const int DEFAULT_TURN_PENALTY = 5;
    static const int DEFAULT_WORD_PENALTY = 10;

    GameRules();

    int getMaxTurns();
    int getStartingCredibility();
    int getWrongTurnPenalty();
    int getWrongWordPenalty();
};

// The engine owns every part of a running game (composition) and runs the turn loop.
// It is a normal class for now. In Phase 8 it will become a Singleton.
class GameEngine
{
private:
    GameRules rules;
    CharacterManager characters;
    Detective detective;
    Cottage cottage;
    Scrabble scrabble;
    TileRack word1Rack;
    TileRack word2Rack;
    GameState state;

    void showStatus();
    void showGameMenu();
    void visitLocation();
    void interviewPerson();
    void collectClue(Clue clue);
    void showClueAgain(Clue clue);
    void wrongTurn(string reason);
    void checkGameOver();

public:
    GameEngine(string detectiveName);
    void run();
};

#endif