// Visual Studio warns about localtime(), so this line turns that warning off
#define _CRT_SECURE_NO_WARNINGS
#include "heist.h"
#include <cstdlib>
#include <ctime>

// ===============================================================
// MODULE 7 - EXCEPTIONS
// ===============================================================
GameException::GameException(string text)
{
    message = text;
}

GameException::~GameException()
{
}

string GameException::getMessage()
{
    return message;
}

FileException::FileException(string text): GameException(text)
{
}

InvalidPositionException::InvalidPositionException(string text): GameException(text)
{
}

SlotFilledException::SlotFilledException(string text): GameException(text)
{
}

WordCompleteException::WordCompleteException(string text): GameException(text)
{
}

RackFullException::RackFullException(string text): GameException(text)
{
}

RackEmptyException::RackEmptyException(string text): GameException(text)
{
}

InvalidWordException::InvalidWordException(string text): GameException(text)
{
}

WordSolvedException::WordSolvedException(string text): GameException(text)
{
}

InvalidAccusationException::InvalidAccusationException(string text): GameException(text)
{
}

// ===============================================================
// MODULE 11 - friend operators for Tile, Clue and Location
// ===============================================================

// A filled tile is printed like [A] and an empty one like [ ]
ostream& operator<<(ostream& out, const Tile& tile)
{
    if(tile.filled)
    {
        out << "[" << tile.tileLetter << "]";
    }
    else
    {
        out << "[ ]";
    }

    return out;
}

// Reads one letter from the stream and puts it in the tile
istream& operator>>(istream& in, Tile& tile)
{
    char letter;

    if(in >> letter)
    {
        tile.tileLetter = letter;
        tile.filled = true;
    }

    return in;
}

// Two tiles are equal when they show the same letter. We use this to compare the typed
// letters with the letters of the target word that came from clue.txt.
bool operator==(const Tile& first, const Tile& second)
{
    return first.tileLetter == second.tileLetter;
}

// Two clues are equal when letter, position and row are all the same
bool operator==(const Clue& first, const Clue& second)
{
    return first.clueLetter == second.clueLetter
        && first.cluePosition == second.cluePosition
        && first.clueRow == second.clueRow;
}

// Prints the name and the search status. The hidden letter is NOT printed on purpose.
ostream& operator<<(ostream& out, const Location& location)
{
    out << location.locName;

    if(location.locSearchFlag)
    {
        out << " - Searched";
    }
    else
    {
        out << " - NOT Searched";
    }

    return out;
}

// Reads "name letter position" (use _ for spaces in the name), for example: Garden R 4
istream& operator>>(istream& in, Location& location)
{
    string name;
    char letter;
    int position;

    if(in >> name >> letter >> position)
    {
        location.locName = replaceUnderscores(name);
        location.letterClueLoc = letter;
        location.boardPosLoc = position;
        location.locRow = WordRow::Word1;
        location.locSearchFlag = false;
    }

    return in;
}

// ===============================================================
// HELPER FUNCTIONS
// ===============================================================

// ---- reading the text files ----

// Reads the next line of the file that is not empty. Our text files start with a blank line,
// so we skip those. Returns false when there is nothing left to read.
bool readDataLine(ifstream& file, string& line)
{
    while(getline(file, line))
    {
        // Files made on Windows can leave a \r at the end of the line, so we remove it
        if(line.length() > 0 && line[line.length() - 1] == '\r')
        {
            line = line.substr(0, line.length() - 1);
        }

        if(line.length() > 0)
        {
            return true;
        }
    }

    return false;
}

// Gives back one column of a line that is separated by | signs (column 0 is the first one).
// If the column doesn't exist we return an empty string.
string getField(string line, int fieldNumber)
{
    int start = 0;

    for(int i = 0; i < fieldNumber; i++)
    {
        // find gives -1 when there is no | left, so that column doesn't exist
        int bar = line.find('|', start);

        if(bar == -1)
        {
            return "";
        }

        start = bar + 1;
    }

    int end = line.find('|', start);

    if(end == -1)
    {
        return line.substr(start);
    }

    return line.substr(start, end - start);
}

// A line with N bars has N + 1 columns
int countFields(string line)
{
    int fields = 1;

    for(int i = 0; i < (int)line.length(); i++)
    {
        if(line[i] == '|')
        {
            fields++;
        }
    }

    return fields;
}

// Turns text like "25" into the number 25. If the text is empty or has anything other
// than digits in it we return -1, which is never a valid number for this game.
int textToNumber(string text)
{
    if(text.length() == 0 || text.length() > 6)
    {
        return -1;
    }

    int number = 0;

    for(int i = 0; i < (int)text.length(); i++)
    {
        if(text[i] < '0' || text[i] > '9')
        {
            return -1;
        }

        // moving the old digits one place left and adding the new digit at the end
        number = number * 10 + (text[i] - '0');
    }

    return number;
}

// Turns a number into text, for example 7 becomes "7". Used when writing the score board.
string numberToText(int number)
{
    if(number == 0)
    {
        return "0";
    }

    string text = "";
    bool negative = number < 0;

    if(negative)
    {
        number = -number;
    }

    while(number > 0)
    {
        // the last digit goes in front, because we are peeling digits off from the right
        text = (char)('0' + number % 10) + text;
        number = number / 10;
    }

    if(negative)
    {
        text = "-" + text;
    }

    return text;
}

// The files use names like Dining_Room, but the player should see Dining Room
string replaceUnderscores(string text)
{
    for(int i = 0; i < (int)text.length(); i++)
    {
        if(text[i] == '_')
        {
            text[i] = ' ';
        }
    }

    return text;
}

// Removes spaces, tabs and \r from both ends of the text
string trimSpaces(string text)
{
    int start = 0;
    int end = (int)text.length() - 1;

    while(start <= end && (text[start] == ' ' || text[start] == '\t' || text[start] == '\r'))
    {
        start++;
    }

    while(end >= start && (text[end] == ' ' || text[end] == '\t' || text[end] == '\r'))
    {
        end--;
    }

    return text.substr(start, end - start + 1);
}

string toUpperCase(string text)
{
    for(int i = 0; i < (int)text.length(); i++)
    {
        if(text[i] >= 'a' && text[i] <= 'z')
        {
            text[i] = text[i] - 'a' + 'A';
        }
    }

    return text;
}

// True when the text is not empty and every character is a letter
bool containsOnlyLetters(string text)
{
    if(text.length() == 0)
    {
        return false;
    }

    for(int i = 0; i < (int)text.length(); i++)
    {
        bool small = text[i] >= 'a' && text[i] <= 'z';
        bool capital = text[i] >= 'A' && text[i] <= 'Z';

        if(!small && !capital)
        {
            return false;
        }
    }

    return true;
}

// Adds spaces after the text so that table columns line up
string padRight(string text, int width)
{
    while((int)text.length() < width)
    {
        text = text + " ";
    }

    return text;
}

// The first line of every data file is a heading. We only check that it has the right
// number of columns, so a file with a broken heading is reported as corrupted.
void checkHeading(string fileName, string headingLine, int expectedFields)
{
    if(countFields(headingLine) != expectedFields)
    {
        throw FileException(fileName + " is corrupted: its heading line does not have " + numberToText(expectedFields) + " columns.");
    }
}

// Prints a whole text file as it is (used for about.txt). Empty or missing files are errors.
void displayTextFile(string fileName)
{
    ifstream file(fileName.c_str());

    if(!file.is_open())
    {
        throw FileException(fileName + " could not be opened.");
    }

    string line;
    bool hasText = false;

    cout << endl;

    while(getline(file, line))
    {
        if(line.length() > 0 && line[line.length() - 1] == '\r')
        {
            line = line.substr(0, line.length() - 1);
        }

        if(trimSpaces(line).length() > 0)
        {
            hasText = true;
        }

        cout << line << endl;
    }

    if(!hasText)
    {
        throw FileException(fileName + " is empty or corrupted.");
    }
}

// ---- reading clue.txt ----

// Finds the profile at the given line number in clue.txt (0 is the first profile).
// It gives back the culprit role and the two words that point to that role.
void loadClueProfile(int column, string& role, string& word1, string& word2)
{
    ifstream file("clue.txt");

    if(!file.is_open())
    {
        throw FileException("clue.txt could not be opened.");
    }

    string line;

    // the first line is just the heading
    if(!readDataLine(file, line))
    {
        throw FileException("clue.txt is empty.");
    }

    checkHeading("clue.txt", line, 3);

    for(int i = 0; i <= column; i++)
    {
        if(!readDataLine(file, line))
        {
            throw FileException("clue.txt does not have enough profiles.");
        }
    }

    role = trimSpaces(getField(line, 0));
    word1 = toUpperCase(trimSpaces(getField(line, 1)));
    word2 = toUpperCase(trimSpaces(getField(line, 2)));

    if(role.length() == 0 || !containsOnlyLetters(word1) || !containsOnlyLetters(word2))
    {
        throw FileException("A profile in clue.txt is incomplete or has a word with non-letters.");
    }
}

// ---- keyboard input and screen helpers ----

string getRowName(WordRow row)
{
    if(row == WordRow::Word1)
    {
        return "Word 1";
    }

    return "Word 2";
}

// Reads one whole line from the keyboard. If the input has ended (for example the
// console was closed) there is nothing more to read, so we free the engine and stop.
string readLine()
{
    string text;

    if(!getline(cin, text))
    {
        cout << endl << "Input ended. Closing the game." << endl;
        GameEngine::releaseInstance();
        exit(0);
    }

    return text;
}

// Reads a number from the keyboard. If the player types anything that is not a
// number we get -1, so the menus can simply treat it as an invalid choice.
int readNumber()
{
    return textToNumber(trimSpaces(readLine()));
}

// Keeps asking until the player types Y or N
bool askYesNo(string question)
{
    while(true)
    {
        cout << question << " (Y/N): ";
        string answer = trimSpaces(readLine());

        if(answer == "Y" || answer == "y")
        {
            return true;
        }

        if(answer == "N" || answer == "n")
        {
            return false;
        }

        cout << "Please type Y or N." << endl;
    }
}

// The detective name can't be empty or have spaces. If it has spaces, the
// player picks if they should become an underscore or a dot.
// The | sign is not allowed because it separates the columns in scoreBoard.txt.
string readDetectiveName()
{
    string name = "";

    while(name.length() == 0)
    {
        cout << endl << "Enter detective name: ";
        name = trimSpaces(readLine());

        if(name.length() == 0)
        {
            cout << "The name can't be empty." << endl;
        }
        else if(name.find('|') != string::npos)
        {
            cout << "The name can't contain the | sign." << endl;
            name = "";
        }
    }

    // find gives -1 if there is no space in the name
    int space = name.find(' ');
    int tab = name.find('\t');

    if(space != -1 || tab != -1)
    {
        int choice = 0;

        while(choice != 1 && choice != 2)
        {
            cout << "The name can't have spaces. Use [1] underscore ( _ ) or [2] dot ( . ) instead? ";
            choice = readNumber();
        }

        char replacement = '_';

        if(choice == 2)
        {
            replacement = '.';
        }

        for(int i = 0; i < (int)name.length(); i++)
        {
            if(name[i] == ' ' || name[i] == '\t')
            {
                name[i] = replacement;
            }
        }
    }

    return name;
}

void waitForEnter()
{
    cout << endl << "Press Enter to continue...";
    readLine();
}

// Clears the console. The command is different on Windows and on other systems.
void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// ---- main menu ----

void displayMainMenu()
{
    cout << endl;
    cout << "===============================================" << endl;
    cout << "|                THE LOCKER HEIST             |" << endl;
    cout << "===============================================" << endl;
    cout << "-------- Main Menu --------" << endl;
    cout << "1. New Game" << endl;
    cout << "2. View Leader/Score Board" << endl;
    cout << "3. About" << endl;
    cout << "4. Rules" << endl;
    cout << "5. Exit" << endl;
    cout << "Choice: ";
}
// The cottage reads its seven locations from locations.txt. The culprit column decides
// which letter each location gives, because every culprit has a different Word 1.
// If loadFromFile throws, the DynamicArray member cleans itself up, so nothing leaks.
Cottage::Cottage(int culpritColumn)
    : locations(TOTAL_LOCATIONS)
{
    loadFromFile(culpritColumn);
}

// Reads the name, position and letter of every location from locations.txt
void Cottage::loadFromFile(int culpritColumn)
{
    ifstream file("locations.txt");

    if(!file.is_open())
    {
        throw FileException("locations.txt could not be opened.");
    }

    string line;

    // the first line is just the heading
    if(!readDataLine(file, line))
    {
        throw FileException("locations.txt is empty.");
    }

    checkHeading("locations.txt", line, 9);

    for(int i = 0; i < TOTAL_LOCATIONS; i++)
    {
        if(!readDataLine(file, line))
        {
            throw FileException("locations.txt has less than 7 locations.");
        }

        string name = replaceUnderscores(trimSpaces(getField(line, 0)));
        int position = textToNumber(trimSpaces(getField(line, 1)));

        // the letters start from the 3rd column, then we move over by the culprit column
        string letter = toUpperCase(trimSpaces(getField(line, 2 + culpritColumn)));

        if(name.length() == 0 || !containsOnlyLetters(letter) || letter.length() != 1 || position < 1 || position > TOTAL_LOCATIONS)
        {
            throw FileException("A line in locations.txt is not valid.");
        }

        locations.add({name, letter[0], position, WordRow::Word1, false});
    }
}

// Deep copy: the DynamicArray copy constructor makes separate memory for the new cottage.
Cottage::Cottage(const Cottage& other)
    : locations(other.locations)
{
}

// Assignment copies the other cottage's locations into our own separate memory.
Cottage& Cottage::operator=(const Cottage& other)
{
    if(this != &other)
    {
        locations = other.locations;
    }

    return *this;
}

// The DynamicArray member frees the location memory by itself when the cottage is destroyed.
Cottage::~Cottage()
{
}

// We check the index first so nobody can reach a location that doesn't exist.
void Cottage::checkIndex(int index)
{
    if(index < 0 || index >= locations.getCount())
    {
        throw InvalidPositionException("That location does not exist.");
    }
}

int Cottage::getLocationCount()
{
    return locations.getCount();
}

string Cottage::getLocationName(int index)
{
    checkIndex(index);
    return locations[index].locName;
}

// Tells us if the detective has searched this location before
bool Cottage::isSearched(int index)
{
    checkIndex(index);
    return locations[index].locSearchFlag;
}

// Gives the letter and position of a location without marking it as searched.
// We use it when the player wants to see an old clue again.
Clue Cottage::getLocationClue(int index)
{
    checkIndex(index);

    Clue clue;
    clue.clueLetter = locations[index].letterClueLoc;
    clue.cluePosition = locations[index].boardPosLoc;
    clue.clueRow = locations[index].locRow;

    return clue;
}

// This shows all locations and lets the player see which ones have already been searched.
// The << operator of Location prints the name and the search status.
void Cottage::displayLocations()
{
    cout << endl;
    cout << "====== Location Menu ======" << endl;

    for(int i = 0; i < locations.getCount(); i++)
    {
        cout << "[" << i + 1 << "] " << locations[i] << endl;
    }

    cout << "===========================" << endl;
}

// Searching marks the location as searched and hands back the clue it was hiding.
// The engine decides what to do with the clue (rack and board).
Clue Cottage::searchLocation(int index)
{
    checkIndex(index);

    locations[index].locSearchFlag = true;

    return getLocationClue(index);
}

// ===============================================================
// MODULE 3 / 9 - Character hierarchy
// MODULE 9: Character is abstract (display() is pure virtual), every derived class overrides it.
// ===============================================================
// Every character stores their name, role, nationality and whether they are the culprit.
Character::Character(string name, string role, string nationality, bool culprit)
{
    characterName = name;
    characterRole = role;
    this->nationality = nationality;
    isCulprit = culprit;
}

// We can use this to get a character's name without directly accessing the data.
string Character::getName()
{
    return characterName;
}

string Character::getRole()
{
    return characterRole;
}

// This will help us check the culprit later during the investigation.
bool Character::getCulprit()
{
    return isCulprit;
}

// The culprit is chosen while the game is running, so we need a way to set it afterwards.
void Character::setCulprit(bool culprit)
{
    isCulprit = culprit;
}

// By default a character can be interviewed at any time. Classes that need a minimum
// credibility override this.
int Character::getRequiredCredibility()
{
    return 0;
}

// The detective doesn't give any Word 2 letter, so the base version does nothing.
void Character::setWord2Clue(char, int)
{
}

Clue Character::getClue()
{
    Clue clue;
    clue.clueLetter = ' ';
    clue.cluePosition = 0;
    clue.clueRow = WordRow::Word2;

    return clue;
}

// The base class has a virtual destructor so derived objects can be safely destroyed.
Character::~Character()
{
}

// The victim is always given the Victim role and is never marked as the culprit.
Victim::Victim(string name, string nationality)
    : Character(name, "Victim", nationality, false)
{
    clueRowChar = WordRow::Word2;
    letterClueChar = ' ';
    boardPosChar = 0;
}

void Victim::display()
{
    cout << "Name = " << characterName << endl;
    cout << "Role = " << characterRole << endl;
    cout << "Nationality = " << nationality << endl;
}

// The business owner only talks to a detective who is really trusted
int Victim::getRequiredCredibility()
{
    return 80;
}

// Stores the Word 2 letter this person will give to the detective
void Victim::setWord2Clue(char letter, int position)
{
    clueRowChar = WordRow::Word2;
    letterClueChar = letter;
    boardPosChar = position;
}

Clue Victim::getClue()
{
    Clue clue;
    clue.clueLetter = letterClueChar;
    clue.cluePosition = boardPosChar;
    clue.clueRow = clueRowChar;

    return clue;
}

// A suspect can have any role and can also be marked as the culprit.
Suspect::Suspect(string name, string role, string nationality, bool culprit)
    : Character(name, role, nationality, culprit)
{
    clueRowChar = WordRow::Word2;
    letterClueChar = ' ';
    boardPosChar = 0;
}

void Suspect::display()
{
    cout << "Name = " << characterName << endl;
    cout << "Role = " << characterRole << endl;
    cout << "Nationality = " << nationality << endl;
}

// Every suspect keeps their own Word 2 letter and position here
void Suspect::setWord2Clue(char letter, int position)
{
    clueRowChar = WordRow::Word2;
    letterClueChar = letter;
    boardPosChar = position;
}

Clue Suspect::getClue()
{
    Clue clue;
    clue.clueLetter = letterClueChar;
    clue.cluePosition = boardPosChar;
    clue.clueRow = clueRowChar;

    return clue;
}

// The detective is also a character but he is not/never the culprit.
// Credibility and turns are stored here, but the engine is the one who changes the turns.
Detective::Detective(string name, string nationality, int startingCredibility)
    : Character(name, "Detective", nationality, false)
{
    credibility = startingCredibility;
    turns = 0;
}

void Detective::display()
{
    cout << "Name = " << characterName << endl;
    cout << "Role = " << characterRole << endl;
    cout << "Nationality = " << nationality << endl;
}

int Detective::getCredibility()
{
    return credibility;
}

int Detective::getTurns()
{
    return turns;
}

// Credibility can go down but never below zero
void Detective::reduceCredibility(int amount)
{
    credibility = credibility - amount;

    if(credibility < 0)
    {
        credibility = 0;
    }
}

void Detective::addTurn()
{
    turns++;
}

// Business partners and other professional connections fall into this group.
BusinessRelations::BusinessRelations(string name, string role, string nationality, bool culprit)
    : Suspect(name, role, nationality, culprit)
{
}

void BusinessRelations::display()
{
    cout << "Name = " << characterName << endl;
    cout << "Role = " << characterRole << endl;
    cout << "Nationality = " << nationality << endl;
}

// Partners need a fairly good credibility before they agree to talk
int BusinessRelations::getRequiredCredibility()
{
    return 50;
}

// The people who work around the cottage are grouped here.
// They can be interviewed at any time, so they use the default credibility of 0.
HouseHelp::HouseHelp(string name, string role, string nationality, bool culprit)
    : Suspect(name, role, nationality, culprit)
{
}

void HouseHelp::display()
{
    cout << "Name = " << characterName << endl;
    cout << "Role = " << characterRole << endl;
    cout << "Nationality = " << nationality << endl;
}

// This group covers people who are personally close to the victim.
CloseRelations::CloseRelations(string name, string role, string nationality, bool culprit)
    : Suspect(name, role, nationality, culprit)
{
}

void CloseRelations::display()
{
    cout << "Name = " << characterName << endl;
    cout << "Role = " << characterRole << endl;
    cout << "Nationality = " << nationality << endl;
}

// The owner's child is panicked and needs a lot of trust before talking
int CloseRelations::getRequiredCredibility()
{
    return 75;
}

// The PA has connections to both the business and personal sides of the victim.
PA::PA(string name, string nationality, bool culprit)
    : Suspect(name, "PA", nationality, culprit),
      BusinessRelations(name, "PA", nationality, culprit),
      CloseRelations(name, "PA", nationality, culprit)
{
}

void PA::display()
{
    cout << "Name = " << characterName << endl;
    cout << "Role = " << characterRole << endl;
    cout << "Nationality = " << nationality << endl;
}

// Both parents have their own value here, so the PA has to pick one. The PA is the
// owner's right hand, so the detective only needs credibility 35.
int PA::getRequiredCredibility()
{
    return 35;
}


// ---- additions to the hierarchy (Modules 9, 11 and 12) ----

string Character::getNationality()
{
    return nationality;
}

// Only Suspect objects (and the classes under it) can be accused
bool Character::isSuspect()
{
    return false;
}

bool Suspect::isSuspect()
{
    return true;
}

// Starts a fresh case with the same Detective object (used when a new game begins)
void Detective::startNewCase(string name, int startingCredibility)
{
    characterName = name;
    credibility = startingCredibility;
    turns = 0;
}

// MODULE 11: prints "Name (Role)". It works with any Character reference,
// so Victim, Suspect, PA... all use this one operator.
ostream& operator<<(ostream& out, Character& character)
{
    out << character.characterName << " (" << character.characterRole << ")";
    return out;
}

// Reads name, role and nationality (use _ for spaces) into an existing character.
// Character is abstract, so we can only fill an object that already exists.
istream& operator>>(istream& in, Character& character)
{
    string name;
    string role;
    string nation;

    if(in >> name >> role >> nation)
    {
        character.characterName = name;
        character.characterRole = replaceUnderscores(role);
        character.nationality = nation;
    }

    return in;
}

// ===============================================================
// CharacterManager
// ===============================================================

// Creates all eight characters from characters.txt and picks the culprit.
CharacterManager::CharacterManager()
{
    totalCharacters = TOTAL_CHARACTERS;
    characters = new Character*[totalCharacters];
    interviewed = new bool[totalCharacters];
    culpritColumn = 0;
    culpritCharacter = -1;

    // start with empty pointers so cleaning up is safe even if the file reading fails halfway
    for(int i = 0; i < totalCharacters; i++)
    {
        characters[i] = nullptr;
        interviewed[i] = false;
    }

    try
    {
        startNewCase();
    }
    catch(GameException&)
    {
        freeMemory();
        throw;
    }
}

// The characters live on the heap so we have to delete them ourselves. The base class
// destructor is virtual, so each object is destroyed properly through its Character pointer.
CharacterManager::~CharacterManager()
{
    freeMemory();
}

// Deletes the character objects but keeps the two arrays, so the manager can be reused
void CharacterManager::clearCharacters()
{
    for(int i = 0; i < totalCharacters; i++)
    {
        delete characters[i];
        characters[i] = nullptr;
        interviewed[i] = false;
    }

    culpritCharacter = -1;
}

void CharacterManager::freeMemory()
{
    clearCharacters();

    delete[] characters;
    delete[] interviewed;

    characters = nullptr;
    interviewed = nullptr;
}

// Used for every New Game: removes the old people, picks a new random culprit and loads again.
// If the file is bad, we clear everything again so no half-made characters are left behind.
void CharacterManager::startNewCase()
{
    clearCharacters();

    try
    {
        loadCharacters();
    }
    catch(GameException&)
    {
        clearCharacters();
        throw;
    }
}

// Picks a culprit and reads every character line from characters.txt
void CharacterManager::loadCharacters()
{
    // The culprit is one of the seven suspects (a number from 0 to 6). The victim isn't in
    // clue.txt, so he can never be chosen.
    culpritColumn = rand() % SUSPECT_COUNT;

    string culpritRole;
    string word1;
    string word2;
    loadClueProfile(culpritColumn, culpritRole, word1, word2);

    ifstream file("characters.txt");

    if(!file.is_open())
    {
        throw FileException("characters.txt could not be opened.");
    }

    string line;

    // the first line is just the heading
    if(!readDataLine(file, line))
    {
        throw FileException("characters.txt is empty.");
    }

    checkHeading("characters.txt", line, 12);

    for(int i = 0; i < totalCharacters; i++)
    {
        if(!readDataLine(file, line))
        {
            throw FileException("characters.txt has less than 8 characters.");
        }

        string name = trimSpaces(getField(line, 0));
        string role = trimSpaces(getField(line, 1));
        string nation = trimSpaces(getField(line, 2));
        int position = textToNumber(trimSpaces(getField(line, 3)));

        // the letters start from the 5th column, then we move over by the culprit column
        string letter = toUpperCase(trimSpaces(getField(line, 4 + culpritColumn)));

        if(name.length() == 0 || role.length() == 0 || !containsOnlyLetters(letter) || letter.length() != 1 || position < 1 || position > totalCharacters)
        {
            throw FileException("A line in characters.txt is not valid.");
        }

        characters[i] = createCharacter(name, role, nation);
        characters[i]->setWord2Clue(letter[0], position);

        // the isCulprit column in the file is always 0, so we set it here while the game runs
        if(role == culpritRole)
        {
            characters[i]->setCulprit(true);
            culpritCharacter = i;
        }
    }

    if(culpritCharacter == -1)
    {
        throw FileException("The culprit role from clue.txt was not found in characters.txt.");
    }
}

// This is the one place where the role text decides which class we need.
// After this everything else works through the Character pointer (polymorphism).
Character* CharacterManager::createCharacter(string name, string role, string nationality)
{
    if(role == "Victim")
    {
        return new Victim(name, nationality);
    }

    if(role == "Cook" || role == "Guard" || role == "Servant")
    {
        return new HouseHelp(name, role, nationality, false);
    }

    if(role == "Partner 1" || role == "Partner 2")
    {
        return new BusinessRelations(name, role, nationality, false);
    }

    if(role == "Child")
    {
        return new CloseRelations(name, role, nationality, false);
    }

    if(role == "PA")
    {
        return new PA(name, nationality, false);
    }

    throw FileException("characters.txt has a role that the game doesn't know: " + role);
}

void CharacterManager::checkIndex(int index)
{
    if(index < 0 || index >= totalCharacters)
    {
        throw InvalidPositionException("That person does not exist.");
    }
}

int CharacterManager::getTotal()
{
    return totalCharacters;
}

string CharacterManager::getName(int index)
{
    checkIndex(index);
    return characters[index]->getName();
}

string CharacterManager::getRole(int index)
{
    checkIndex(index);
    return characters[index]->getRole();
}

string CharacterManager::getNationality(int index)
{
    checkIndex(index);
    return characters[index]->getNationality();
}

bool CharacterManager::isInterviewed(int index)
{
    checkIndex(index);
    return interviewed[index];
}

// Each class decides by itself if it can be accused (polymorphism, no role text checks)
bool CharacterManager::isSuspect(int index)
{
    checkIndex(index);
    return characters[index]->isSuspect();
}

// Each class knows its own credibility requirement, so we just ask the object
int CharacterManager::getRequiredCredibility(int index)
{
    checkIndex(index);
    return characters[index]->getRequiredCredibility();
}

// Gives the letter and position of a person without marking them as interviewed
Clue CharacterManager::getClue(int index)
{
    checkIndex(index);
    return characters[index]->getClue();
}

// Marks the person as interviewed and gives back the clue they were holding
Clue CharacterManager::interview(int index)
{
    checkIndex(index);

    interviewed[index] = true;

    return characters[index]->getClue();
}

// Returns true if the accused person is the culprit. The victim can never be accused.
bool CharacterManager::accuse(int index)
{
    checkIndex(index);

    if(!characters[index]->isSuspect())
    {
        throw InvalidAccusationException(characters[index]->getName() + " is not a suspect and cannot be accused.");
    }

    return characters[index]->getCulprit();
}

// This is the same column number that the cottage and board use to find their letters
int CharacterManager::getCulpritColumn()
{
    return culpritColumn;
}

string CharacterManager::getCulpritName()
{
    return characters[culpritCharacter]->getName();
}

string CharacterManager::getCulpritRole()
{
    return characters[culpritCharacter]->getRole();
}

string CharacterManager::getCulpritNationality()
{
    return characters[culpritCharacter]->getNationality();
}

// Shows all eight people and whether the detective has talked to them.
// The << operator of Character prints "Name (Role)".
void CharacterManager::displayMenu()
{
    cout << endl;
    cout << "====== Character Menu ======" << endl;

    for(int i = 0; i < totalCharacters; i++)
    {
        cout << "[" << i + 1 << "] " << *characters[i];

        if(interviewed[i])
        {
            cout << " - Interviewed";
        }
        else
        {
            cout << " - NOT Interviewed";
        }

        cout << endl;
    }

    cout << "============================" << endl;
}

// Calls the display() of the real object (Victim, Suspect, PA...) - runtime polymorphism
void CharacterManager::displayCharacter(int index)
{
    checkIndex(index);
    characters[index]->display();
}

// The board has two rows: row 0 has 7 tiles and row 1 has 8 tiles (a jagged layout).
// Each row is a DynamicArray<Tile>. The two target words for the culprit come from clue.txt.
Scrabble::Scrabble(int culpritColumn)
{
    loadClueProfile(culpritColumn, culpritRole, targetWord1, targetWord2);

    if((int)targetWord1.length() != WORD1_LENGTH || (int)targetWord2.length() != WORD2_LENGTH)
    {
        throw FileException("The words in clue.txt have the wrong length.");
    }

    word1Solved = false;
    word2Solved = false;

    buildEmptyRows();
}

// Gives each row its own memory and fills it with empty tiles
void Scrabble::buildEmptyRows()
{
    board[0] = DynamicArray<Tile>(WORD1_LENGTH);
    board[1] = DynamicArray<Tile>(WORD2_LENGTH);

    for(int i = 0; i < WORD1_LENGTH; i++)
    {
        board[0].add({' ', false});
    }

    for(int i = 0; i < WORD2_LENGTH; i++)
    {
        board[1].add({' ', false});
    }
}

// Deep copy: each DynamicArray row copies its own memory, so the two boards stay separate
Scrabble::Scrabble(const Scrabble& other)
    : targetWord1(other.targetWord1),
      targetWord2(other.targetWord2),
      culpritRole(other.culpritRole),
      word1Solved(other.word1Solved),
      word2Solved(other.word2Solved)
{
    board[0] = other.board[0];
    board[1] = other.board[1];
}

Scrabble& Scrabble::operator=(const Scrabble& other)
{
    if(this != &other)
    {
        targetWord1 = other.targetWord1;
        targetWord2 = other.targetWord2;
        culpritRole = other.culpritRole;
        word1Solved = other.word1Solved;
        word2Solved = other.word2Solved;

        board[0] = other.board[0];
        board[1] = other.board[1];
    }

    return *this;
}

// The DynamicArray rows free their own memory, so nothing has to be deleted by hand here
Scrabble::~Scrabble()
{
}

int Scrabble::getRowNumber(WordRow row)
{
    if(row == WordRow::Word1)
    {
        return 0;
    }

    return 1;
}

int Scrabble::getRowLength(WordRow row)
{
    if(row == WordRow::Word1)
    {
        return WORD1_LENGTH;
    }

    return WORD2_LENGTH;
}

int Scrabble::getLength(WordRow row)
{
    return getRowLength(row);
}

// Puts the letter of a clue on the board at its position (positions start from 1).
// It throws an exception if the position is wrong, the row is already finished or the slot is taken.
void Scrabble::placeLetter(Clue clue)
{
    int rowNumber = getRowNumber(clue.clueRow);
    int length = getRowLength(clue.clueRow);

    if(clue.cluePosition < 1 || clue.cluePosition > length)
    {
        throw InvalidPositionException("That position is not on " + getRowName(clue.clueRow) + ".");
    }

    if(isRowComplete(clue.clueRow))
    {
        throw WordCompleteException(getRowName(clue.clueRow) + " is already complete.");
    }

    // the position of a tile is its index in the row, so position 1 is index 0
    int index = clue.cluePosition - 1;

    if(board[rowNumber][index].filled)
    {
        throw SlotFilledException("That slot on " + getRowName(clue.clueRow) + " is already filled.");
    }

    board[rowNumber][index].tileLetter = clue.clueLetter;
    board[rowNumber][index].filled = true;
}

// A row is complete when every slot in it has a letter
bool Scrabble::isRowComplete(WordRow row)
{
    return getFilledCount(row) == getRowLength(row);
}

int Scrabble::getFilledCount(WordRow row)
{
    int rowNumber = getRowNumber(row);
    int length = getRowLength(row);
    int filledCount = 0;

    for(int i = 0; i < length; i++)
    {
        if(board[rowNumber][i].filled)
        {
            filledCount++;
        }
    }

    return filledCount;
}

// The real words that came from clue.txt
string Scrabble::getTargetWord(WordRow row)
{
    if(row == WordRow::Word1)
    {
        return targetWord1;
    }

    return targetWord2;
}

// The culprit role as written in clue.txt
string Scrabble::getCulpritRole()
{
    return culpritRole;
}

bool Scrabble::isSolved(WordRow row)
{
    if(row == WordRow::Word1)
    {
        return word1Solved;
    }

    return word2Solved;
}

// Compares the typed word with the target word from clue.txt, letter by letter.
// A wrong word throws InvalidWordException. A correct word marks the row as solved.
void Scrabble::checkWord(WordRow row, string typedWord)
{
    if(isSolved(row))
    {
        throw WordSolvedException(getRowName(row) + " is already solved.");
    }

    if(!isRowComplete(row))
    {
        throw InvalidWordException(getRowName(row) + " is not complete yet.");
    }

    string typed = toUpperCase(typedWord);
    string target = getTargetWord(row);

    if(typed.length() != target.length())
    {
        throw InvalidWordException("That word does not have " + numberToText((int)target.length()) + " letters.");
    }

    for(int i = 0; i < (int)target.length(); i++)
    {
        Tile typedTile = {typed[i], true};
        Tile targetTile = {target[i], true};

        // uses the overloaded == for Tile
        if(!(typedTile == targetTile))
        {
            throw InvalidWordException("That is not the correct word.");
        }
    }

    if(row == WordRow::Word1)
    {
        word1Solved = true;
    }
    else
    {
        word2Solved = true;
    }
}

// Draws one row. Empty slots show as [ ] and finished rows get a note at the end.
void Scrabble::displayRow(WordRow row, ostream& out)
{
    int rowNumber = getRowNumber(row);

    out << getRowName(row) << ": ";

    for(int i = 0; i < getRowLength(row); i++)
    {
        out << board[rowNumber][i] << " ";
    }

    if(isSolved(row))
    {
        out << "-> SOLVED";
    }
    else if(isRowComplete(row))
    {
        out << "-> COMPLETE";
    }

    out << endl;
}

void Scrabble::display()
{
    cout << *this;
}

// MODULE 11: prints the whole board to any output stream
ostream& operator<<(ostream& out, Scrabble& scrabble)
{
    out << endl;
    out << "Scrabble Board:" << endl;

    scrabble.displayRow(WordRow::Word1, out);
    scrabble.displayRow(WordRow::Word2, out);

    return out;
}

// MODULE 11: reads "row position letter" (for example: 1 3 A) and places that letter.
// The board can throw its normal exceptions if the position is wrong or already filled.
istream& operator>>(istream& in, Scrabble& scrabble)
{
    int rowNumber;
    int position;
    char letter;

    if(in >> rowNumber >> position >> letter)
    {
        if(rowNumber != 1 && rowNumber != 2)
        {
            throw InvalidPositionException("The row must be 1 or 2.");
        }

        Clue clue;
        clue.clueLetter = letter;
        clue.cluePosition = position;
        clue.clueRow = WordRow::Word1;

        if(rowNumber == 2)
        {
            clue.clueRow = WordRow::Word2;
        }

        scrabble.placeLetter(clue);
    }

    return in;
}
// The rack gets space for as many tiles as the word needs. The tiles and their
// board positions are kept in two DynamicArrays that line up with each other.
TileRack::TileRack(int size)
    : tiles(size),
      positions(size),
      capacity(size < 1 ? 1 : size)
{
}

// Deep copy so the two racks don't share the same memory
TileRack::TileRack(const TileRack& other)
    : tiles(other.tiles),
      positions(other.positions),
      capacity(other.capacity)
{
}

TileRack& TileRack::operator=(const TileRack& other)
{
    if(this != &other)
    {
        tiles = other.tiles;
        positions = other.positions;
        capacity = other.capacity;
    }

    return *this;
}

// The DynamicArray members free their memory automatically
TileRack::~TileRack()
{
}

// Adds a collected letter to the rack. The rack keeps its tiles in board order, so we first
// look for the place where this position belongs.
void TileRack::addTile(char letter, int position)
{
    if(isFull())
    {
        throw RackFullException("The rack is full.");
    }

    if(position < 1)
    {
        throw InvalidPositionException("A board position starts from 1.");
    }

    int place = 0;

    while(place < positions.getCount() && positions[place] < position)
    {
        place++;
    }

    if(place < positions.getCount() && positions[place] == position)
    {
        throw SlotFilledException("The rack already has a tile for that position.");
    }

    tiles.insertAt(place, {letter, true});
    positions.insertAt(place, position);
}

// Removes the tile that belongs to the given board position
void TileRack::removeTile(int position)
{
    if(isEmpty())
    {
        throw RackEmptyException("The rack is empty.");
    }

    int found = -1;

    for(int i = 0; i < positions.getCount(); i++)
    {
        if(positions[i] == position)
        {
            found = i;
        }
    }

    if(found == -1)
    {
        throw InvalidPositionException("There is no tile for that position in the rack.");
    }

    tiles.removeAt(found);
    positions.removeAt(found);
}

int TileRack::getCount() const
{
    return tiles.getCount();
}

bool TileRack::isFull() const
{
    return tiles.getCount() >= capacity;
}

bool TileRack::isEmpty() const
{
    return tiles.getCount() == 0;
}

// Gives the letters in board order as plain text, for example "LOOTERS"
string TileRack::getText() const
{
    string text = "";

    for(int i = 0; i < tiles.getCount(); i++)
    {
        text += tiles[i].tileLetter;
    }

    return text;
}

// Prints every letter with its board position in brackets, like A(3)
void TileRack::display() const
{
    if(isEmpty())
    {
        cout << "(empty)";
        return;
    }

    for(int i = 0; i < tiles.getCount(); i++)
    {
        cout << tiles[i].tileLetter << "(" << positions[i] << ") ";
    }
}

// MODULE 11: joins two racks into one new rack with a space tile between them.
// If Word 1 is LOOTERS and Word 2 is HERITAGE, the new rack reads "LOOTERS HERITAGE".
// Both original racks stay unchanged.
TileRack TileRack::operator+(const TileRack& other) const
{
    TileRack combined(capacity + other.capacity + 1);

    for(int i = 0; i < tiles.getCount(); i++)
    {
        combined.tiles.add(tiles[i]);
        combined.positions.add(positions[i]);
    }

    // the space between the two words (position 0 because it is not a real board slot)
    combined.tiles.add({' ', true});
    combined.positions.add(0);

    for(int i = 0; i < other.tiles.getCount(); i++)
    {
        combined.tiles.add(other.tiles[i]);
        combined.positions.add(other.positions[i]);
    }

    return combined;
}

// ===============================================================
// MODULE 6 - GameRules
// ===============================================================

// Removes every space from the text ("- 05" becomes "-05")
static string removeSpaces(string text)
{
    string result = "";

    for(int i = 0; i < (int)text.length(); i++)
    {
        if(text[i] != ' ' && text[i] != '\t')
        {
            result += text[i];
        }
    }

    return result;
}

// Makes a rule name easy to compare: "Max Turns", "Max_Turns" and "max turns" all become MAXTURNS
static string makeRuleKey(string text)
{
    string result = "";
    text = toUpperCase(text);

    for(int i = 0; i < (int)text.length(); i++)
    {
        if(text[i] != ' ' && text[i] != '\t' && text[i] != '_')
        {
            result += text[i];
        }
    }

    return result;
}

// Starts with the default values, then replaces them with whatever rules.txt says.
// Spaces around the names and numbers are allowed. A missing or broken rule keeps its default.
GameRules::GameRules()
{
    maxTurns = DEFAULT_MAX_TURNS;
    startingCredibility = DEFAULT_CREDIBILITY;
    wrongTurnPenalty = DEFAULT_TURN_PENALTY;
    wrongWordPenalty = DEFAULT_WORD_PENALTY;

    ifstream file("rules.txt");

    if(!file.is_open())
    {
        cout << "rules.txt could not be opened, so the default rules will be used." << endl;
        return;
    }

    string line;
    bool foundMaxTurns = false;
    bool foundCredibility = false;
    bool foundTurnPenalty = false;
    bool foundWordPenalty = false;
    bool brokenLine = false;

    while(readDataLine(file, line))
    {
        int equals = line.find('=');

        if(equals == -1)
        {
            brokenLine = true;
            continue;
        }

        string key = makeRuleKey(line.substr(0, equals));
        string valueText = removeSpaces(line.substr(equals + 1));

        // the win and lose lines are only text, so there is no number to read
        if(key == "WINCONDITION" || key == "LOSECONDITION")
        {
            continue;
        }

        // penalties are written like -5 in the file, but we want the plain amount, so we skip the minus.
        // Only the two penalty rules may have a minus. For the others a minus makes the value invalid.
        bool isPenaltyRule = (key == "EVERYWRONGTURN" || key == "EVERYWRONGWORD");

        if(isPenaltyRule && valueText.length() > 0 && valueText[0] == '-')
        {
            valueText = valueText.substr(1);
        }

        int value = textToNumber(valueText);

        if(key == "MAXTURNS" || key == "STARTINGCREDIBILITY" || key == "EVERYWRONGTURN" || key == "EVERYWRONGWORD")
        {
            // a rule must be a number bigger than zero, otherwise we keep the default
            if(value <= 0)
            {
                brokenLine = true;
            }
            else if(key == "MAXTURNS")
            {
                maxTurns = value;
                foundMaxTurns = true;
            }
            else if(key == "STARTINGCREDIBILITY")
            {
                startingCredibility = value;
                foundCredibility = true;
            }
            else if(key == "EVERYWRONGTURN")
            {
                wrongTurnPenalty = value;
                foundTurnPenalty = true;
            }
            else
            {
                wrongWordPenalty = value;
                foundWordPenalty = true;
            }
        }
    }

    if(brokenLine || !foundMaxTurns || !foundCredibility || !foundTurnPenalty || !foundWordPenalty)
    {
        cout << "Some rules in rules.txt are missing or not valid, so default values are used for them." << endl;
    }
}

int GameRules::getMaxTurns()
{
    return maxTurns;
}

int GameRules::getStartingCredibility()
{
    return startingCredibility;
}

int GameRules::getWrongTurnPenalty()
{
    return wrongTurnPenalty;
}

int GameRules::getWrongWordPenalty()
{
    return wrongWordPenalty;
}

// Shows the real content of rules.txt. If the file is missing or empty we show the default rules.
void GameRules::displayRules()
{
    cout << endl;
    cout << "-------- Rules --------" << endl;

    ifstream file("rules.txt");
    string line;
    int shownLines = 0;

    if(file.is_open())
    {
        while(readDataLine(file, line))
        {
            cout << replaceUnderscores(line) << endl;
            shownLines++;
        }
    }

    if(shownLines == 0)
    {
        cout << "(rules.txt was not found or is empty, so these are the default rules)" << endl;
        cout << "Max Turns = " << DEFAULT_MAX_TURNS << endl;
        cout << "Starting Credibility = " << DEFAULT_CREDIBILITY << endl;
        cout << "Every Wrong Turn = -" << DEFAULT_TURN_PENALTY << endl;
        cout << "Every Wrong Word = -" << DEFAULT_WORD_PENALTY << endl;
        cout << "Win Condition = Accuse Correct Culprit" << endl;
        cout << "Lose Condition = Credibility Zero Or Turns Exhausted" << endl;
    }

    cout << "-----------------------" << endl;
    cout << "Rules used by the game: " << maxTurns << " turns, " << startingCredibility << " starting credibility, -"
         << wrongTurnPenalty << " per wrong step, -" << wrongWordPenalty << " per wrong word." << endl;
}

// ===============================================================
// MODULE 6 - ScoreBoard (leader/scoreBoard.txt)
// ===============================================================

ScoreBoard::ScoreBoard()
    : fileName("leader/scoreBoard.txt")
{
}

ScoreBoard::ScoreBoard(string file)
    : fileName(file)
{
}

// A record needs 6 columns, a WIN/LOSE result and numbers for credibility and turns left
bool ScoreBoard::isValidRecord(string line)
{
    if(countFields(line) != 6)
    {
        return false;
    }

    string result = getField(line, 1);

    if(getField(line, 0).length() == 0 || getField(line, 4).length() == 0 || getField(line, 5).length() == 0)
    {
        return false;
    }

    if(result != "WIN" && result != "LOSE")
    {
        return false;
    }

    return textToNumber(getField(line, 2)) >= 0 && textToNumber(getField(line, 3)) >= 0;
}

// Prints every saved record. A missing file or a wrong heading is an error (exception).
// A single damaged line is skipped and counted, so the other records can still be read.
void ScoreBoard::displayAll()
{
    ifstream file(fileName.c_str());

    if(!file.is_open())
    {
        throw FileException(fileName + " could not be opened.");
    }

    string line;

    if(!readDataLine(file, line))
    {
        throw FileException(fileName + " is empty.");
    }

    if(countFields(line) != 6 || getField(line, 0) != "Detective")
    {
        throw FileException(fileName + " is corrupted: the heading line is wrong.");
    }

    cout << endl;
    cout << "-------- Leader/Score Board --------" << endl;
    cout << padRight("Detective", 18) << padRight("Result", 8) << padRight("Credibility", 13)
         << padRight("Turns_Left", 12) << padRight("Culprit", 14) << "Date" << endl;

    int goodRecords = 0;
    int badRecords = 0;

    while(readDataLine(file, line))
    {
        if(!isValidRecord(line))
        {
            badRecords++;
            continue;
        }

        cout << padRight(getField(line, 0), 18) << padRight(getField(line, 1), 8) << padRight(getField(line, 2), 13)
             << padRight(getField(line, 3), 12) << padRight(getField(line, 4), 14) << getField(line, 5) << endl;

        goodRecords++;
    }

    if(goodRecords == 0)
    {
        cout << "No records saved yet." << endl;
    }

    if(badRecords > 0)
    {
        cout << endl << badRecords << " damaged line(s) in the file were skipped." << endl;
    }
}

// Adds one record at the end of the file. Old records are never touched because the file is
// opened in append mode. If the file is missing or empty, the heading line is written first.
void ScoreBoard::addRecord(string detectiveName, string result, int credibility, int turnsLeft, string culprit)
{
    bool needsHeading = false;
    bool needsNewLine = false;

    ifstream existing(fileName.c_str(), ios::binary);

    if(!existing.is_open())
    {
        needsHeading = true;
    }
    else
    {
        string line;

        if(!readDataLine(existing, line))
        {
            needsHeading = true;
        }
        else if(countFields(line) != 6 || getField(line, 0) != "Detective")
        {
            throw FileException(fileName + " is corrupted, so the result was not saved.");
        }

        // if the last record has no line break at the end, our record would stick to it
        existing.clear();
        existing.seekg(0, ios::end);

        if(existing.tellg() > 0)
        {
            existing.seekg(-1, ios::end);
            char lastCharacter = '\n';
            existing.get(lastCharacter);
            needsNewLine = (lastCharacter != '\n');
        }
    }

    existing.close();

    // names and roles must not contain spaces or | because that would break the columns
    for(int i = 0; i < (int)detectiveName.length(); i++)
    {
        if(detectiveName[i] == ' ' || detectiveName[i] == '|')
        {
            detectiveName[i] = '_';
        }
    }

    for(int i = 0; i < (int)culprit.length(); i++)
    {
        if(culprit[i] == ' ' || culprit[i] == '|')
        {
            culprit[i] = '_';
        }
    }

    // turns left is written with two digits, like 05
    string turnsText = numberToText(turnsLeft);

    if(turnsLeft >= 0 && turnsLeft < 10)
    {
        turnsText = "0" + turnsText;
    }

    ofstream out(fileName.c_str(), ios::app);

    if(!out.is_open())
    {
        throw FileException(fileName + " could not be opened for saving.");
    }

    if(needsNewLine)
    {
        out << endl;
    }

    if(needsHeading)
    {
        out << "Detective|Result|Credibility|Turns_Left|Culprit|Date" << endl;
    }

    out << detectiveName << "|" << result << "|" << credibility << "|" << turnsText << "|" << culprit << "|" << getTodayDate() << endl;

    if(!out)
    {
        throw FileException("Writing to " + fileName + " failed.");
    }
}

// Today's date as DD-MM-YY, the same style as the sample file (for example 11-10-26)
string ScoreBoard::getTodayDate()
{
    time_t now = time(0);
    tm* localTime = localtime(&now);
    char buffer[16];

    strftime(buffer, sizeof(buffer), "%d-%m-%y", localTime);

    return string(buffer);
}

// ===============================================================
// MODULE 12 - GameEngine (Singleton)
// ===============================================================

// The single engine starts as a null pointer. getInstance() creates it the first time.
GameEngine* GameEngine::instance = nullptr;

// Private constructor: only getInstance() can create the engine.
// The members are created in the same order they are declared in the class. The rules come
// first, then the characters pick the culprit, and the cottage and board use that culprit.
// (MODULE 10: composition - these members live and die together with the engine.)
GameEngine::GameEngine()
    : rules(),
      characters(),
      detective("Unknown", "Not specified", rules.getStartingCredibility()),
      cottage(characters.getCulpritColumn()),
      scrabble(characters.getCulpritColumn()),
      word1Rack(Scrabble::WORD1_LENGTH),
      word2Rack(Scrabble::WORD2_LENGTH),
      scoreBoard(nullptr),
      state(GameState::Menu),
      culpritRevealed(false)
{
}

GameEngine::~GameEngine()
{
}

// Gives the one engine. If it does not exist yet, it is made now. If the constructor throws
// (for example a data file is missing), instance stays null and the next call tries again.
GameEngine& GameEngine::getInstance()
{
    if(instance == nullptr)
    {
        instance = new GameEngine();
    }

    return *instance;
}

// Deletes the engine when the program ends so no memory is left behind
void GameEngine::releaseInstance()
{
    delete instance;
    instance = nullptr;
}

// MODULE 10 - ASSOCIATION: the engine only uses the score board that main() owns
void GameEngine::setScoreBoard(ScoreBoard* board)
{
    scoreBoard = board;
}

// Resets everything for a fresh game. The same engine object is reused, so every part is
// rebuilt here: new rules, a new random culprit, a new detective, cottage, board and racks.
// The state stays Menu until every step has worked, so a file error can't leave a half-started game.
void GameEngine::startNewGame(string detectiveName)
{
    state = GameState::Menu;
    culpritRevealed = false;

    rules = GameRules();
    characters.startNewCase();

    detective.startNewCase(detectiveName, rules.getStartingCredibility());

    // new objects are built first and then copied in, using the deep copy assignment operators
    cottage = Cottage(characters.getCulpritColumn());
    scrabble = Scrabble(characters.getCulpritColumn());
    word1Rack = TileRack(Scrabble::WORD1_LENGTH);
    word2Rack = TileRack(Scrabble::WORD2_LENGTH);

    state = GameState::Playing;
}

// The line that is shown before every turn
void GameEngine::showStatus()
{
    cout << endl;
    cout << "Credibility: " << detective.getCredibility() << " | Turns used: " << detective.getTurns() << " / " << rules.getMaxTurns() << endl;

    cout << "Word 1 Rack: ";
    word1Rack.display();
    cout << endl;

    cout << "Word 2 Rack: ";
    word2Rack.display();
    cout << endl;
}

void GameEngine::showGameMenu()
{
    cout << endl;
    cout << "==== Game Menu ====" << endl;
    cout << "1. Visit a Location" << endl;
    cout << "2. Interview a Person" << endl;
    cout << "3. View Scrabble Board (free - no turn will be charged)" << endl;
    cout << "4. Form a Word" << endl;
    cout << "5. Accuse a Suspect" << endl;
    cout << "6. Quit" << endl;
}

// A new letter is placed on the board and also saved in the correct rack. The board goes first,
// because it checks the position. If it refuses the letter, it throws an exception and the
// rack has not been touched yet, so there is nothing to undo.
void GameEngine::collectClue(Clue clue)
{
    scrabble.placeLetter(clue);

    if(clue.clueRow == WordRow::Word1)
    {
        word1Rack.addTile(clue.clueLetter, clue.cluePosition);
    }
    else
    {
        word2Rack.addTile(clue.clueLetter, clue.cluePosition);
    }

    cout << "Letter " << clue.clueLetter << " collected at position " << clue.cluePosition << " of " << getRowName(clue.clueRow) << ". Letter has been placed." << endl;
}

// Used when the player asks for an old clue again. Nothing new is placed on the board.
void GameEngine::showClueAgain(Clue clue)
{
    cout << "Letter " << clue.clueLetter << " is at position " << clue.cluePosition << " of " << getRowName(clue.clueRow) << " (it is already on the board)." << endl;
}

// A wrong step costs credibility. The turn itself is counted by the caller.
void GameEngine::wrongTurn(string reason)
{
    detective.reduceCredibility(rules.getWrongTurnPenalty());

    cout << "Wrong step! " << reason << " (-" << rules.getWrongTurnPenalty() << " credibility)" << endl;
}

// The game ends as a loss when credibility hits zero or the turns are finished.
// A game that was already won or lost is not checked again.
void GameEngine::checkGameOver()
{
    if(state != GameState::Playing)
    {
        return;
    }

    if(detective.getCredibility() <= 0)
    {
        cout << endl << "Your credibility has run out!" << endl;
        state = GameState::Lost;
    }
    else if(detective.getTurns() >= rules.getMaxTurns())
    {
        cout << endl << "You have used all your turns!" << endl;
        state = GameState::Lost;
    }
}

// Shows WIN or LOSE with the turns, the credibility left and the culprit.
// MODULE 11: GameEngine is a friend of Character, so it reads the detective's name directly.
void GameEngine::showResult()
{
    cout << endl;

    if(state == GameState::Won)
    {
        cout << detective.characterName << " WIN!" << endl;
    }
    else
    {
        cout << detective.characterName << " LOSE!" << endl;
    }

    cout << "Final credibility: " << detective.getCredibility() << " || Turns used: " << detective.getTurns()
         << " || Culprit: " << characters.getCulpritRole() << " " << characters.getCulpritName() << endl;
}

// Writes the finished game into leader/scoreBoard.txt. We save the turns that were LEFT.
void GameEngine::saveResult()
{
    if(scoreBoard == nullptr)
    {
        return;
    }

    string result = "LOSE";

    if(state == GameState::Won)
    {
        result = "WIN";
    }

    int turnsLeft = rules.getMaxTurns() - detective.getTurns();

    if(turnsLeft < 0)
    {
        turnsLeft = 0;
    }

    scoreBoard->addRecord(detective.characterName, result, detective.getCredibility(), turnsLeft, characters.getCulpritRole());

    cout << "Result saved to the Leader/Score Board." << endl;
}

// Shows the location menu until the player searches something or goes back.
// Saying No to a question only takes us back to this menu, it doesn't cost a turn.
void GameEngine::visitLocation()
{
    bool done = false;

    while(!done)
    {
        cottage.displayLocations();
        cout << "Pick (0 to go back): ";
        int pick = readNumber();

        if(pick == 0)
        {
            return;
        }

        if(pick < 1 || pick > cottage.getLocationCount())
        {
            cout << "Invalid location!" << endl;
            continue;
        }

        int index = pick - 1;
        string name = cottage.getLocationName(index);

        if(!cottage.isSearched(index))
        {
            if(!askYesNo("You have NOT searched the " + name + " yet. Search?"))
            {
                continue;
            }

            detective.addTurn();
            collectClue(cottage.searchLocation(index));
            done = true;
        }
        else
        {
            if(!askYesNo("You have already searched the " + name + ". Search again?"))
            {
                continue;
            }

            // searching the same place again gives nothing new, so it is a wrong step
            detective.addTurn();
            showClueAgain(cottage.getLocationClue(index));
            wrongTurn("You wasted a turn on a place you already searched.");
            done = true;
        }
    }
}

// Same idea as visitLocation, but a person can also refuse to talk if the
// detective's credibility is lower than what that person needs.
void GameEngine::interviewPerson()
{
    bool done = false;

    while(!done)
    {
        characters.displayMenu();
        cout << "Pick (0 to go back): ";
        int pick = readNumber();

        if(pick == 0)
        {
            return;
        }

        if(pick < 1 || pick > characters.getTotal())
        {
            cout << "Invalid person!" << endl;
            continue;
        }

        int index = pick - 1;
        string name = characters.getName(index);

        if(!characters.isInterviewed(index))
        {
            if(!askYesNo("You have NOT interviewed " + name + " yet. Interview?"))
            {
                continue;
            }

            detective.addTurn();

            int needed = characters.getRequiredCredibility(index);

            if(detective.getCredibility() < needed)
            {
                // the person refuses, so nothing is collected and the turn is wasted
                cout << name << " refuses to talk to you. They need your credibility to be at least " << needed << "." << endl;
                wrongTurn("You tried to interview someone who doesn't trust you yet.");
            }
            else
            {
                collectClue(characters.interview(index));
            }

            done = true;
        }
        else
        {
            if(!askYesNo("You have already interviewed " + name + ". Interview again?"))
            {
                continue;
            }

            // asking the same person again gives nothing new, so it is a wrong step
            detective.addTurn();
            showClueAgain(characters.getClue(index));
            wrongTurn("You wasted a turn on someone you already interviewed.");
            done = true;
        }
    }
}

// MODULE 14 - Word formation. The menu shows both rows and their status.
// Looking at the menu, choosing a row that is not ready or already solved, and going back
// are all free. A turn is only used when the detective really types a word.
void GameEngine::formWord()
{
    while(state == GameState::Playing)
    {
        cout << endl;
        cout << "====== Form a Word ======" << endl;

        for(int i = 0; i < 2; i++)
        {
            WordRow row = WordRow::Word1;

            if(i == 1)
            {
                row = WordRow::Word2;
            }

            cout << "[" << i + 1 << "] " << getRowName(row) << " (" << scrabble.getLength(row) << " letters) - ";

            if(scrabble.isSolved(row))
            {
                cout << "Solved";
            }
            else if(scrabble.isRowComplete(row))
            {
                cout << "Ready to form";
            }
            else
            {
                cout << "Not complete (" << scrabble.getFilledCount(row) << " of " << scrabble.getLength(row) << " letters)";
            }

            cout << endl;
        }

        cout << "=========================" << endl;
        cout << "Pick (0 to go back): ";
        int pick = readNumber();

        if(pick == 0)
        {
            return;
        }

        if(pick != 1 && pick != 2)
        {
            cout << "Invalid choice!" << endl;
            continue;
        }

        WordRow row = WordRow::Word1;

        if(pick == 2)
        {
            row = WordRow::Word2;
        }

        if(scrabble.isSolved(row))
        {
            cout << getRowName(row) << " is already solved. No turn was used." << endl;
            continue;
        }

        if(!scrabble.isRowComplete(row))
        {
            cout << getRowName(row) << " is not complete yet. Collect all its letters first. No turn was used." << endl;
            continue;
        }

        attemptWord(row);
        return;
    }
}

// The detective types the word. A wrong word costs credibility and a turn, and the detective
// can try again until the word is right, the game ends, or he decides to stop.
void GameEngine::attemptWord(WordRow row)
{
    cout << endl;
    scrabble.displayRow(row);

    while(state == GameState::Playing)
    {
        cout << "Enter " << getRowName(row) << " (" << scrabble.getLength(row) << " letters, just press Enter to go back): ";
        string typed = trimSpaces(readLine());

        if(typed.length() == 0)
        {
            return;
        }

        if(!containsOnlyLetters(typed))
        {
            cout << "A word can only have letters. No turn was used." << endl;
            continue;
        }

        detective.addTurn();

        try
        {
            scrabble.checkWord(row, typed);

            cout << "Correct! " << getRowName(row) << " is solved: " << scrabble.getTargetWord(row) << endl;
            revealCulprit();
            return;
        }
        catch(InvalidWordException& error)
        {
            // a wrong word is a normal part of the game, so it is handled here
            detective.reduceCredibility(rules.getWrongWordPenalty());
            cout << "Wrong word! " << error.getMessage() << " (-" << rules.getWrongWordPenalty() << " credibility)" << endl;
        }

        checkGameOver();

        if(state != GameState::Playing)
        {
            return;
        }

        if(!askYesNo("Try again?"))
        {
            return;
        }
    }
}

// When both words are solved the culprit is shown (only once).
// The role comes from clue.txt and the rack + rack gives the combined clue.
void GameEngine::revealCulprit()
{
    if(culpritRevealed || !scrabble.isSolved(WordRow::Word1) || !scrabble.isSolved(WordRow::Word2))
    {
        return;
    }

    culpritRevealed = true;

    // MODULE 11: the + operator joins the two racks with a space in between
    TileRack combinedClue = word1Rack + word2Rack;

    cout << endl;
    cout << "Combined clue: " << combinedClue.getText() << endl;
    cout << "Both words solved: " << scrabble.getTargetWord(WordRow::Word1) << " + " << scrabble.getTargetWord(WordRow::Word2)
         << " = " << characters.getCulpritNationality() << " -> " << scrabble.getCulpritRole() << " is the Culprit! ("
         << characters.getCulpritName() << ")" << endl;
}

// MODULE 14 - Accusation. Only suspects are shown, so the victim can't be accused.
// Backing out is free. A correct accusation wins the game. A wrong one costs a turn and
// the normal wrong step penalty (the manual says -5 credibility for each wrong step).
void GameEngine::accuseSuspect()
{
    // collect the characters who can be accused
    int suspectIndex[8];
    int suspectCount = 0;

    for(int i = 0; i < characters.getTotal(); i++)
    {
        if(characters.isSuspect(i))
        {
            suspectIndex[suspectCount] = i;
            suspectCount++;
        }
    }

    while(true)
    {
        cout << endl;
        cout << "====== Accuse a Suspect ======" << endl;

        for(int i = 0; i < suspectCount; i++)
        {
            cout << "[" << i + 1 << "] " << characters.getName(suspectIndex[i]) << " (" << characters.getRole(suspectIndex[i]) << ")" << endl;
        }

        cout << "==============================" << endl;
        cout << "Pick (0 to go back): ";
        int pick = readNumber();

        if(pick == 0)
        {
            return;
        }

        if(pick < 1 || pick > suspectCount)
        {
            cout << "Invalid suspect!" << endl;
            continue;
        }

        int index = suspectIndex[pick - 1];
        string name = characters.getName(index);

        if(!askYesNo("Do you really want to accuse " + name + "?"))
        {
            continue;
        }

        detective.addTurn();

        cout << endl << "Accuse: ";
        characters.displayCharacter(index);

        if(characters.accuse(index))
        {
            cout << name << " is the culprit!" << endl;
            state = GameState::Won;
        }
        else
        {
            cout << name << " is NOT the culprit." << endl;
            wrongTurn("You accused the wrong person.");
        }

        return;
    }
}

// The main game loop. It keeps showing the menu until the game is won, lost or the player quits.
void GameEngine::run()
{
    cout << endl << "A culprit has been secretly chosen. The game begins!" << endl;

    while(state == GameState::Playing)
    {
        showStatus();
        showGameMenu();
        cout << "--- TURN " << detective.getTurns() + 1 << " ---" << endl;
        cout << "Choice: ";

        int choice = readNumber();

        switch(choice)
        {
            case 1:
                visitLocation();
                break;

            case 2:
                interviewPerson();
                break;

            case 3:
                // looking at the board is free, so no turn is added
                cout << scrabble;
                break;

            case 4:
                formWord();
                break;

            case 5:
                accuseSuspect();
                break;

            case 6:
                if(askYesNo("Are you sure you want to quit this game?"))
                {
                    state = GameState::Exit;
                    cout << endl << "You left the investigation." << endl;
                }
                break;

            default:
                cout << endl << "Invalid choice!" << endl;
        }

        checkGameOver();
    }

    if(state == GameState::Won || state == GameState::Lost)
    {
        showResult();
        saveResult();
        waitForEnter();
        clearScreen();
    }

    // the engine goes back to the menu state so a new game can be started
    state = GameState::Menu;
}
