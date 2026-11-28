#include "heist.h"
#include <cstdlib>

// ===============================================================
// EXCEPTIONS (written early, in Phase 2 - 4. Module 7 / Phase 8 will build on them)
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

FileException::FileException(string text)
    : GameException(text)
{
}

InvalidPositionException::InvalidPositionException(string text)
    : GameException(text)
{
}

SlotFilledException::SlotFilledException(string text)
    : GameException(text)
{
}

WordCompleteException::WordCompleteException(string text)
    : GameException(text)
{
}

RackFullException::RackFullException(string text)
    : GameException(text)
{
}

RackEmptyException::RackEmptyException(string text)
    : GameException(text)
{
}

// ===============================================================
// HELPER FUNCTIONS
// ===============================================================

// ---- PHASE 2: reading the text files ----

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

// ---- PHASE 5: helpers for the game menus ----

string getRowName(WordRow row)
{
    if(row == WordRow::Word1)
    {
        return "Word 1";
    }

    return "Word 2";
}

// ---- PHASE 2: reading clue.txt ----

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

    for(int i = 0; i <= column; i++)
    {
        if(!readDataLine(file, line))
        {
            throw FileException("clue.txt does not have enough profiles.");
        }
    }

    role = getField(line, 0);
    word1 = getField(line, 1);
    word2 = getField(line, 2);

    if(role.length() == 0 || word1.length() == 0 || word2.length() == 0)
    {
        throw FileException("A profile in clue.txt is incomplete.");
    }
}

// Reads one whole line from the keyboard. If the input has ended (for example the
// console was closed) there is nothing more to read, so we stop the program.
string readLine()
{
    string text;

    if(!getline(cin, text))
    {
        cout << endl << "Input ended. Closing the game." << endl;
        exit(0);
    }

    return text;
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

// Reads a number from the keyboard. If the player types anything that is not a
// number we get -1, so the menus can simply treat it as an invalid choice.
int readNumber()
{
    return textToNumber(readLine());
}

// Keeps asking until the player types Y or N
bool askYesNo(string question)
{
    while(true)
    {
        cout << question << " (Y/N): ";
        string answer = readLine();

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
string readDetectiveName()
{
    string name = "";

    while(name.length() == 0)
    {
        cout << endl << "Enter detective name: ";
        name = readLine();

        if(name.length() == 0)
        {
            cout << "The name can't be empty." << endl;
        }
    }

    // find gives -1 if there is no space in the name
    int space = name.find(' ');

    if(space != -1)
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
            if(name[i] == ' ')
            {
                name[i] = replacement;
            }
        }
    }

    return name;
}

// ---- PHASE 1: main menu ----

void displayMainMenu()
{
    cout<<endl;
    cout << "====================================" << endl;
    cout << "          THE LOCKER HEIST          " << endl;
    cout << "====================================" << endl;

    cout << "1. New Game" << endl;
    cout << "2. View Leader/Score Board" << endl;
    cout << "3. About" << endl;
    cout << "4. Rules" << endl;
    cout << "5. Exit" << endl;

    cout << "Enter your choice = ";
}

// ===============================================================
// PHASE 1 - Cottage
// (the constructor, copy constructor, assignment operator and destructor are Phase 1.
//  Loading from locations.txt and the search/getter functions were added in Phase 3 and 5.)
// ===============================================================

// The cottage reads its seven locations from locations.txt. The culprit column decides
// which letter each location gives, because every culprit has a different Word 1.
Cottage::Cottage(int culpritColumn)
{
    totalLocations = TOTAL_LOCATIONS;
    locations = new Location[totalLocations];

    // if the file is bad we free the array first, because the destructor won't run for us
    try
    {
        loadFromFile(culpritColumn);
    }
    catch(GameException&)
    {
        delete[] locations;
        throw;
    }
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

    for(int i = 0; i < totalLocations; i++)
    {
        if(!readDataLine(file, line))
        {
            throw FileException("locations.txt has less than 7 locations.");
        }

        string name = replaceUnderscores(getField(line, 0));
        int position = textToNumber(getField(line, 1));

        // the letters start from the 3rd column, then we move over by the culprit column
        string letter = getField(line, 2 + culpritColumn);

        if(name.length() == 0 || letter.length() != 1 || position < 1 || position > totalLocations)
        {
            throw FileException("A line in locations.txt is not valid.");
        }

        locations[i] = {name, letter[0], position, WordRow::Word1, false};
    }
}

// A separate copy of the cottage is made so the two objects don't share the same memory.
Cottage::Cottage(const Cottage& other)
{
    totalLocations = other.totalLocations;
    locations = new Location[totalLocations];

    for(int i = 0; i < totalLocations; i++)
    {
        locations[i] = other.locations[i];
    }
}

// When assigning one cottage to another, we first clear the old memory and then copy the locations.
Cottage& Cottage::operator=(const Cottage& other)
{
    if(this != &other)
    {
        delete[] locations;

        totalLocations = other.totalLocations;
        locations = new Location[totalLocations];

        for(int i = 0; i < totalLocations; i++)
        {
            locations[i] = other.locations[i];
        }
    }

    return *this;
}

// The dynamically allocated location array is no longer needed when the cottage is destroyed.
Cottage::~Cottage()
{
    delete[] locations;
}

// We check the index first so nobody can reach a location that doesn't exist.
void Cottage::checkIndex(int index)
{
    if(index < 0 || index >= totalLocations)
    {
        throw InvalidPositionException("That location does not exist.");
    }
}

int Cottage::getLocationCount()
{
    return totalLocations;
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
void Cottage::displayLocations()
{
    cout<<endl;
    cout << "====== Location Menu ======" << endl;

    for(int i = 0; i < totalLocations; i++)
    {
        cout << "[" << i + 1 << "] " << locations[i].locName;

        if(locations[i].locSearchFlag)
        {
            cout << " - Searched";
        }
        else
        {
            cout << " - NOT Searched";
        }

        cout << endl;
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
// PHASE 1 - Character hierarchy
// (the getRequiredCredibility, setWord2Clue and getClue parts were added in Phase 2,
//  and the Detective credibility/turns part in Phase 5)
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

// ===============================================================
// PHASE 2 - CharacterManager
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
        loadCharacters();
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

void CharacterManager::freeMemory()
{
    for(int i = 0; i < totalCharacters; i++)
    {
        delete characters[i];
        characters[i] = nullptr;
    }

    delete[] characters;
    delete[] interviewed;

    characters = nullptr;
    interviewed = nullptr;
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

    for(int i = 0; i < totalCharacters; i++)
    {
        if(!readDataLine(file, line))
        {
            throw FileException("characters.txt has less than 8 characters.");
        }

        string name = getField(line, 0);
        string role = getField(line, 1);
        string nationality = getField(line, 2);
        int position = textToNumber(getField(line, 3));

        // the letters start from the 5th column, then we move over by the culprit column
        string letter = getField(line, 4 + culpritColumn);

        if(name.length() == 0 || role.length() == 0 || letter.length() != 1 || position < 1 || position > totalCharacters)
        {
            throw FileException("A line in characters.txt is not valid.");
        }

        characters[i] = createCharacter(name, role, nationality);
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

bool CharacterManager::isInterviewed(int index)
{
    checkIndex(index);
    return interviewed[index];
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

// Shows all eight people and whether the detective has talked to them
void CharacterManager::displayMenu()
{
    cout << endl;
    cout << "====== Character Menu ======" << endl;

    for(int i = 0; i < totalCharacters; i++)
    {
        cout << "[" << i + 1 << "] " << characters[i]->getName() << " (" << characters[i]->getRole() << ")";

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

// ===============================================================
// PHASE 3 - Scrabble board
// ===============================================================

// The board is a jagged array: row 0 has 7 tiles and row 1 has 8 tiles.
// The two target words for the culprit are loaded from clue.txt.
Scrabble::Scrabble(int culpritColumn)
{
    string role;
    loadClueProfile(culpritColumn, role, targetWord1, targetWord2);

    // we check the lengths before allocating anything, so there is nothing to clean up on error
    if((int)targetWord1.length() != WORD1_LENGTH || (int)targetWord2.length() != WORD2_LENGTH)
    {
        throw FileException("The words in clue.txt have the wrong length.");
    }

    board = new Tile*[2];
    board[0] = new Tile[WORD1_LENGTH];
    board[1] = new Tile[WORD2_LENGTH];

    for(int i = 0; i < WORD1_LENGTH; i++)
    {
        board[0][i] = {' ', false};
    }

    for(int i = 0; i < WORD2_LENGTH; i++)
    {
        board[1][i] = {' ', false};
    }
}

// Deep copy: the new board gets its own rows so changing one board doesn't change the other
Scrabble::Scrabble(const Scrabble& other)
{
    targetWord1 = other.targetWord1;
    targetWord2 = other.targetWord2;

    board = new Tile*[2];
    board[0] = new Tile[WORD1_LENGTH];
    board[1] = new Tile[WORD2_LENGTH];

    for(int i = 0; i < WORD1_LENGTH; i++)
    {
        board[0][i] = other.board[0][i];
    }

    for(int i = 0; i < WORD2_LENGTH; i++)
    {
        board[1][i] = other.board[1][i];
    }
}

// Assignment does the same copy, but first it has to free the rows it was using
Scrabble& Scrabble::operator=(const Scrabble& other)
{
    if(this != &other)
    {
        delete[] board[0];
        delete[] board[1];
        delete[] board;

        targetWord1 = other.targetWord1;
        targetWord2 = other.targetWord2;

        board = new Tile*[2];
        board[0] = new Tile[WORD1_LENGTH];
        board[1] = new Tile[WORD2_LENGTH];

        for(int i = 0; i < WORD1_LENGTH; i++)
        {
            board[0][i] = other.board[0][i];
        }

        for(int i = 0; i < WORD2_LENGTH; i++)
        {
            board[1][i] = other.board[1][i];
        }
    }

    return *this;
}

// Rows are deleted first, then the array that held them
Scrabble::~Scrabble()
{
    delete[] board[0];
    delete[] board[1];
    delete[] board;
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
    int rowNumber = getRowNumber(row);
    int length = getRowLength(row);

    for(int i = 0; i < length; i++)
    {
        if(!board[rowNumber][i].filled)
        {
            return false;
        }
    }

    return true;
}

// We will need the real words later to check what the detective types
string Scrabble::getTargetWord(WordRow row)
{
    if(row == WordRow::Word1)
    {
        return targetWord1;
    }

    return targetWord2;
}

// Draws both rows. Empty slots show as [ ] and complete rows get a note at the end.
void Scrabble::display()
{
    cout << endl;
    cout << "Scrabble Board:" << endl;

    for(int row = 0; row < 2; row++)
    {
        WordRow currentRow = WordRow::Word1;

        if(row == 1)
        {
            currentRow = WordRow::Word2;
        }

        cout << getRowName(currentRow) << ": ";

        for(int i = 0; i < getRowLength(currentRow); i++)
        {
            if(board[row][i].filled)
            {
                cout << "[" << board[row][i].tileLetter << "] ";
            }
            else
            {
                cout << "[ ] ";
            }
        }

        if(isRowComplete(currentRow))
        {
            cout << "-> COMPLETE";
        }

        cout << endl;
    }
}

// ===============================================================
// PHASE 4 - TileRack
// ===============================================================

// The rack gets space for as many tiles as the word needs. Tiles and their
// board positions are kept in two arrays that line up with each other.
TileRack::TileRack(int size)
{
    capacity = size;
    count = 0;
    tiles = new Tile[capacity];
    positions = new int[capacity];

    for(int i = 0; i < capacity; i++)
    {
        tiles[i] = {' ', false};
        positions[i] = 0;
    }
}

// Deep copy so the two racks don't share the same arrays
TileRack::TileRack(const TileRack& other)
{
    capacity = other.capacity;
    count = other.count;
    tiles = new Tile[capacity];
    positions = new int[capacity];

    for(int i = 0; i < capacity; i++)
    {
        tiles[i] = other.tiles[i];
        positions[i] = other.positions[i];
    }
}

TileRack& TileRack::operator=(const TileRack& other)
{
    if(this != &other)
    {
        delete[] tiles;
        delete[] positions;

        capacity = other.capacity;
        count = other.count;
        tiles = new Tile[capacity];
        positions = new int[capacity];

        for(int i = 0; i < capacity; i++)
        {
            tiles[i] = other.tiles[i];
            positions[i] = other.positions[i];
        }
    }

    return *this;
}

TileRack::~TileRack()
{
    delete[] tiles;
    delete[] positions;
}

// Adds a collected letter to the next free place in the rack
void TileRack::addTile(char letter, int position)
{
    if(isFull())
    {
        throw RackFullException("The rack is full.");
    }

    tiles[count] = {letter, true};
    positions[count] = position;
    count++;
}

// Removes the tile that belongs to the given board position and shifts the rest left.
// The game doesn't need this yet, but a rack should be able to give tiles back as well.
void TileRack::removeTile(int position)
{
    if(isEmpty())
    {
        throw RackEmptyException("The rack is empty.");
    }

    int found = -1;

    for(int i = 0; i < count; i++)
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

    for(int i = found; i < count - 1; i++)
    {
        tiles[i] = tiles[i + 1];
        positions[i] = positions[i + 1];
    }

    count--;
    tiles[count] = {' ', false};
    positions[count] = 0;
}

int TileRack::getCount()
{
    return count;
}

bool TileRack::isFull()
{
    return count == capacity;
}

bool TileRack::isEmpty()
{
    return count == 0;
}

// Prints every letter with its board position in brackets, like A(3)
void TileRack::display()
{
    if(isEmpty())
    {
        cout << "(empty)";
        return;
    }

    for(int i = 0; i < count; i++)
    {
        cout << tiles[i].tileLetter << "(" << positions[i] << ") ";
    }
}

// ===============================================================
// PHASE 5 - GameRules (only loads the numbers; displaying rules.txt is Phase 7)
// ===============================================================

// Starts with the default values, then replaces them with whatever rules.txt says.
// A missing or broken line just keeps its default.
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
    bool brokenLine = false;

    while(readDataLine(file, line))
    {
        int equals = line.find('=');

        if(equals == -1)
        {
            brokenLine = true;
            continue;
        }

        string key = line.substr(0, equals);
        string valueText = line.substr(equals + 1);

        // penalties are written like -5 in the file, but we want the plain amount, so we skip the minus
        if(valueText.length() > 0 && valueText[0] == '-')
        {
            valueText = valueText.substr(1);
        }

        int value = textToNumber(valueText);

        // lines like Win_Condition=... give -1 here and are simply ignored
        if(value > 0)
        {
            if(key == "Max_Turns")
            {
                maxTurns = value;
            }
            else if(key == "Starting_Credibility")
            {
                startingCredibility = value;
            }
            else if(key == "Every_Wrong_Turn")
            {
                wrongTurnPenalty = value;
            }
            else if(key == "Every_Wrong_Word")
            {
                wrongWordPenalty = value;
            }
        }
    }

    if(brokenLine)
    {
        cout << "Some lines in rules.txt were not valid, so default values are used for them." << endl;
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

// ===============================================================
// PHASE 5 - GameEngine (turn loop, location search, interviews, credibility)
// ===============================================================

// The members are created in the same order they are declared in the class. The rules come
// first, then the characters pick the culprit, and the cottage and board use that culprit.
GameEngine::GameEngine(string detectiveName)
    : rules(),
      characters(),
      detective(detectiveName, "Not specified", rules.getStartingCredibility()),
      cottage(characters.getCulpritColumn()),
      scrabble(characters.getCulpritColumn()),
      word1Rack(Scrabble::WORD1_LENGTH),
      word2Rack(Scrabble::WORD2_LENGTH)
{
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
    cout << "[1] Visit a Location" << endl;
    cout << "[2] Interview a Person" << endl;
    cout << "[3] View Scrabble Board (free - no turn)" << endl;
    cout << "[4] Form a Word" << endl;
    cout << "[5] Accuse a Suspect" << endl;
    cout << "[6] Quit" << endl;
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
// PHASE 6 (not done yet): winning by accusing the culprit, and the -10 for a wrong word.
// PHASE 7 (not done yet): writing the result to leader/scoreBoard.txt.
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

    if(state == GameState::Lost)
    {
        cout << detective.getName() << " LOSE!" << endl;
        cout << "Final credibility: " << detective.getCredibility() << " || Turns used: " << detective.getTurns() << " || Culprit: " << characters.getCulpritRole() << " " << characters.getCulpritName() << endl;
    }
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

// The main game loop. It keeps showing the menu until the game is lost or the player quits.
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
                scrabble.display();
                break;

            case 4:
                // PHASE 6 - placeholder: forming and checking words will go here
                cout << endl << "Forming words will be added in the next part of the game." << endl;
                break;

            case 5:
                // PHASE 6 - placeholder: accusing a suspect and the win condition will go here
                cout << endl << "Accusing a suspect will be added in the next part of the game." << endl;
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
}