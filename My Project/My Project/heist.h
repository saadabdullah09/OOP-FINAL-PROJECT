#ifndef HEIST_H
#define HEIST_H

#include<iostream>
#include<string>
#include<fstream>
using namespace std;

// ===============================================================
// MODULE 1 - FOUNDATION: structs and enums
// Structs are used to group related values together so they can be passed around
// as one unit (for example a Clue carries a letter, its position and its row).
// ===============================================================

// Stores a single letter tile on the Scrabble board.
// MODULE 11: the friend operators let us print, read and compare tiles easily.
struct Tile
{
    char tileLetter;
    bool filled;

    friend ostream& operator<<(ostream& out, const Tile& tile);
    friend istream& operator>>(istream& in, Tile& tile);
    friend bool operator==(const Tile& first, const Tile& second);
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

    // MODULE 11: two clues are equal when letter, position and row are all the same
    friend bool operator==(const Clue& first, const Clue& second);
};

// Stores information about each cottage location
struct Location
{
    string locName;
    char letterClueLoc;
    int boardPosLoc;
    WordRow locRow;
    bool locSearchFlag;

    // MODULE 11: friend stream operators for a location
    friend ostream& operator<<(ostream& out, const Location& location);
    friend istream& operator>>(istream& in, Location& location);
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
// MODULE 7 - EXCEPTIONS
// Every error in the game is a GameException, so main() can catch them all in one place.
// Each derived class describes one kind of problem, so the catch blocks in main() can
// give a clear message for each of them.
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

// Thrown when a board position, rack position or array index is out of range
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

// Thrown when the word typed by the detective is not the correct word
class InvalidWordException : public GameException
{
public:
    InvalidWordException(string text);
};

// Thrown when the detective tries to solve a word that was already solved
class WordSolvedException : public GameException
{
public:
    WordSolvedException(string text);
};

// Thrown when someone who can't be accused (like the victim) is accused
class InvalidAccusationException : public GameException
{
public:
    InvalidAccusationException(string text);
};

// ===============================================================
// MODULE 8 - TEMPLATES: DynamicArray<T>
// A generic array that grows by itself. It is used by Cottage (DynamicArray<Location>),
// Scrabble (DynamicArray<Tile>) and TileRack (DynamicArray<Tile> and DynamicArray<int>).
// "count" is how many items are really stored and "capacity" is how many fit in the memory
// we have allocated. Template code must be visible wherever it is used, so the full
// definitions are in this header and not in heist.cpp.
// ===============================================================
template <typename T>
class DynamicArray
{
private:
    T* data;
    int capacity;
    int count;

    void grow();

public:
    DynamicArray(int startCapacity = 4);
    DynamicArray(const DynamicArray<T>& other);
    DynamicArray<T>& operator=(const DynamicArray<T>& other);
    ~DynamicArray();

    void add(T item);
    void insertAt(int index, T item);
    void removeAt(int index);
    void clear();

    T& operator[](int index);
    const T& operator[](int index) const;

    int getCount() const;
    int getCapacity() const;
    bool isEmpty() const;
};

// A new array always gets space for at least one item. "()" after new[] sets every item to zero/empty.
template <typename T>
DynamicArray<T>::DynamicArray(int startCapacity)
{
    if(startCapacity < 1)
    {
        startCapacity = 1;
    }

    capacity = startCapacity;
    count = 0;
    data = new T[capacity]();
}

// Deep copy: the new array gets its own memory so changing one does not change the other
template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray<T>& other)
{
    capacity = other.capacity;
    count = other.count;
    data = new T[capacity]();

    for(int i = 0; i < count; i++)
    {
        data[i] = other.data[i];
    }
}

// Assignment makes the new memory first and only then frees the old one,
// so the array is still valid if the allocation fails.
template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(const DynamicArray<T>& other)
{
    if(this != &other)
    {
        T* newData = new T[other.capacity]();

        for(int i = 0; i < other.count; i++)
        {
            newData[i] = other.data[i];
        }

        delete[] data;

        data = newData;
        capacity = other.capacity;
        count = other.count;
    }

    return *this;
}

template <typename T>
DynamicArray<T>::~DynamicArray()
{
    delete[] data;
}

// Doubles the capacity and moves the old items into the bigger memory block
template <typename T>
void DynamicArray<T>::grow()
{
    int newCapacity = capacity * 2;
    T* bigger = new T[newCapacity]();

    for(int i = 0; i < count; i++)
    {
        bigger[i] = data[i];
    }

    delete[] data;

    data = bigger;
    capacity = newCapacity;
}

// Adds an item at the end, growing the array first if it is full
template <typename T>
void DynamicArray<T>::add(T item)
{
    if(count == capacity)
    {
        grow();
    }

    data[count] = item;
    count++;
}

// Inserts an item at the given index and moves the later items one place to the right
template <typename T>
void DynamicArray<T>::insertAt(int index, T item)
{
    if(index < 0 || index > count)
    {
        throw InvalidPositionException("Cannot insert outside the array.");
    }

    if(count == capacity)
    {
        grow();
    }

    for(int i = count; i > index; i--)
    {
        data[i] = data[i - 1];
    }

    data[index] = item;
    count++;
}

// Removes the item at the index and moves the later items one place to the left
template <typename T>
void DynamicArray<T>::removeAt(int index)
{
    if(index < 0 || index >= count)
    {
        throw InvalidPositionException("Cannot remove outside the array.");
    }

    for(int i = index; i < count - 1; i++)
    {
        data[i] = data[i + 1];
    }

    count--;
}

// The memory stays allocated, we only forget the stored items
template <typename T>
void DynamicArray<T>::clear()
{
    count = 0;
}

// Checked access: only the items that were really added can be reached
template <typename T>
T& DynamicArray<T>::operator[](int index)
{
    if(index < 0 || index >= count)
    {
        throw InvalidPositionException("Array index is out of range.");
    }

    return data[index];
}

template <typename T>
const T& DynamicArray<T>::operator[](int index) const
{
    if(index < 0 || index >= count)
    {
        throw InvalidPositionException("Array index is out of range.");
    }

    return data[index];
}

template <typename T>
int DynamicArray<T>::getCount() const
{
    return count;
}

template <typename T>
int DynamicArray<T>::getCapacity() const
{
    return capacity;
}

template <typename T>
bool DynamicArray<T>::isEmpty() const
{
    return count == 0;
}

// ===============================================================
// Small helper functions that are used by many classes
// ===============================================================

// Reading the text files
bool readDataLine(ifstream& file, string& line);
string getField(string line, int fieldNumber);
int countFields(string line);
int textToNumber(string text);
string numberToText(int number);
string replaceUnderscores(string text);
string trimSpaces(string text);
string toUpperCase(string text);
bool containsOnlyLetters(string text);
string padRight(string text, int width);
void checkHeading(string fileName, string headingLine, int expectedFields);
void loadClueProfile(int column, string& role, string& word1, string& word2);
void displayTextFile(string fileName);

// Keyboard input and screen helpers for the menus
string getRowName(WordRow row);
string readLine();
int readNumber();
bool askYesNo(string question);
string readDetectiveName();
void waitForEnter();
void clearScreen();

// Main menu
void displayMainMenu();

// ===============================================================
// MODULE 4 - Cottage
// MODULE 10 - AGGREGATION: the Cottage holds a DynamicArray of Location structs.
// The locations are separate objects the cottage only gathers together.
// ===============================================================

// The cottage holds the seven locations. Each one gives a letter for Word 1.
class Cottage
{
private:
    static const int TOTAL_LOCATIONS = 7;

    // ORIGINAL raw DMA version (kept as a comment because Module 8 asks us not to delete it):
    // Location* locations;
    // int totalLocations;
    DynamicArray<Location> locations;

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
// MODULE 3 - Character hierarchy (abstract base, diamond inheritance for PA)
// ===============================================================

// MODULE 9: Character is abstract. display() is pure virtual, so every derived class
// must override it and the right version is chosen at run time (polymorphism).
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
    string getNationality();
    bool getCulprit();
    void setCulprit(bool culprit);

    // These have a default version here and the classes that need them override them.
    virtual int getRequiredCredibility();
    virtual bool isSuspect();
    virtual void setWord2Clue(char letter, int position);
    virtual Clue getClue();
    virtual ~Character();

    // MODULE 11 - GameEngine is a friend class, so it can read the protected data directly.
    friend class GameEngine;

    // Stream operators are friends because they need the protected data. Character is abstract,
    // so they work on a Character reference and any derived object can be passed to them.
    friend ostream& operator<<(ostream& out, Character& character);
    friend istream& operator>>(istream& in, Character& character);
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
    bool isSuspect() override;
    void setWord2Clue(char letter, int position) override;
    Clue getClue() override;
};

class Detective : public Character
{
private:
    // credibility and turns are tracked here during the game
    int credibility;
    int turns;

public:
    Detective(string name, string nationality, int startingCredibility);
    void display() override;

    int getCredibility();
    int getTurns();
    void reduceCredibility(int amount);
    void addTurn();

    // Used by the singleton GameEngine to start a fresh case with the same Detective object
    void startNewCase(string name, int startingCredibility);
};

// These groups separate the suspects according to their connection to the victim.
// Virtual inheritance means the PA gets only ONE Suspect part (solves the diamond problem).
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
// CharacterManager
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
    void clearCharacters();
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

    // Throws away the old people, picks a new random culprit and loads everybody again
    void startNewCase();

    int getTotal();
    string getName(int index);
    string getRole(int index);
    string getNationality(int index);
    bool isInterviewed(int index);
    bool isSuspect(int index);
    int getRequiredCredibility(int index);
    Clue getClue(int index);
    Clue interview(int index);
    bool accuse(int index);
    int getCulpritColumn();
    string getCulpritName();
    string getCulpritRole();
    string getCulpritNationality();
    void displayMenu();
    void displayCharacter(int index);
};

// ===============================================================
// MODULE 4 - Scrabble board
// ===============================================================

// The Scrabble board has two rows: 7 slots for Word 1 and 8 slots for Word 2.
class Scrabble
{
private:
    // ORIGINAL raw DMA version (kept as a comment, see Module 8):
    // Tile** board;
    DynamicArray<Tile> board[2];

    string targetWord1;
    string targetWord2;
    string culpritRole;
    bool word1Solved;
    bool word2Solved;

    int getRowNumber(WordRow row);
    int getRowLength(WordRow row);
    void buildEmptyRows();

public:
    static const int WORD1_LENGTH = 7;
    static const int WORD2_LENGTH = 8;

    Scrabble(int culpritColumn);
    Scrabble(const Scrabble& other);
    Scrabble& operator=(const Scrabble& other);
    ~Scrabble();

    void placeLetter(Clue clue);
    bool isRowComplete(WordRow row);
    int getFilledCount(WordRow row);
    int getLength(WordRow row);
    string getTargetWord(WordRow row);
    string getCulpritRole();
    bool isSolved(WordRow row);
    void checkWord(WordRow row, string typedWord);
    void displayRow(WordRow row, ostream& out = cout);
    void display();

    // MODULE 11 - friend stream operators (they need the private board)
    friend ostream& operator<<(ostream& out, Scrabble& scrabble);
    friend istream& operator>>(istream& in, Scrabble& scrabble);
};

// ===============================================================
// MODULE 5 - TileRack
// ===============================================================

// A rack keeps the tiles the detective has collected, along with their board positions.
// The tiles are kept in board order, so a complete rack reads like the word itself.
class TileRack
{
private:
    // ORIGINAL raw DMA version (kept as a comment, see Module 8):
    // Tile* tiles;
    // int* positions;
    // int capacity;
    // int count;
    DynamicArray<Tile> tiles;
    DynamicArray<int> positions;
    int capacity;

public:
    TileRack(int size);
    TileRack(const TileRack& other);
    TileRack& operator=(const TileRack& other);
    ~TileRack();

    void addTile(char letter, int position);
    void removeTile(int position);
    int getCount() const;
    bool isFull() const;
    bool isEmpty() const;
    string getText() const;
    void display() const;

    // MODULE 11 - joins two racks with a space tile between them, like "LOOTERS HERITAGE"
    TileRack operator+(const TileRack& other) const;
};

// ===============================================================
// MODULE 6 - GameRules, ScoreBoard
// ===============================================================

// Loads the numbers from rules.txt. If the file is missing or broken we use the default values.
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
    void displayRules();
};

// Keeps the saved results of all finished games in leader/scoreBoard.txt.
// The GameEngine only USES it (association), it does not own it.
class ScoreBoard
{
private:
    string fileName;

    bool isValidRecord(string line);

public:
    ScoreBoard();
    ScoreBoard(string file);

    void displayAll();
    void addRecord(string detectiveName, string result, int credibility, int turnsLeft, string culprit);
    static string getTodayDate();
};

// ===============================================================
// MODULE 12 - GameEngine (Singleton)
// MODULE 10 - COMPOSITION: the engine owns the Detective, Cottage, Scrabble and the two
// TileRacks. They are created with the engine and destroyed with it.
// MODULE 10 - ASSOCIATION: the engine only points to the ScoreBoard, it does not own it.
// ===============================================================
class GameEngine
{
private:
    // The one and only engine. It is created the first time getInstance() is called.
    static GameEngine* instance;

    GameRules rules;
    CharacterManager characters;
    Detective detective;
    Cottage cottage;
    Scrabble scrabble;
    TileRack word1Rack;
    TileRack word2Rack;
    ScoreBoard* scoreBoard;
    GameState state;
    bool culpritRevealed;

    // The constructor is private so nobody can make a second engine.
    // Copying is also blocked (these are declared but never written).
    GameEngine();
    GameEngine(const GameEngine& other);
    GameEngine& operator=(const GameEngine& other);

    void showStatus();
    void showGameMenu();
    void visitLocation();
    void interviewPerson();
    void formWord();
    void attemptWord(WordRow row);
    void revealCulprit();
    void accuseSuspect();
    void collectClue(Clue clue);
    void showClueAgain(Clue clue);
    void wrongTurn(string reason);
    void checkGameOver();
    void showResult();
    void saveResult();

public:
    ~GameEngine();

    static GameEngine& getInstance();
    static void releaseInstance();

    void setScoreBoard(ScoreBoard* board);
    void startNewGame(string detectiveName);
    void run();
};

#endif
