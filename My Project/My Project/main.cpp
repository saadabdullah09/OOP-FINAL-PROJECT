#include "heist.h"
#include <cstdlib>
#include <ctime>

// The driver file: it shows the main menu and starts the game through the GameEngine singleton.
// Every exception that is thrown anywhere in the game ends up in the catch blocks here (Module 7).
int main(int argc, char* argv[])
{
    GameState gameState = GameState::Menu;

    // rand() is used to pick the culprit, so we seed it once with the current time.
    // Optional: "heist 42" starts the game with seed 42, which repeats the same culprit (useful for testing).
    unsigned int seed = (unsigned int)time(0);

    if(argc > 1)
    {
        seed = (unsigned int)textToNumber(argv[1]);
    }

    srand(seed);

    // The score board is owned here. The engine only gets a pointer to it (association).
    ScoreBoard scoreBoard;

    cout << "Welcome to THE LOCKER HEIST!" << endl;
    cout << "A mysterious theft has taken place at a wealthy owner's cottage." << endl;
    cout << "Your job is to investigate and identify the culprit." << endl;

    while(gameState != GameState::Exit)
    {
        displayMainMenu();
        int input = readNumber();

        MenuChoice choice = static_cast<MenuChoice>(input);

        try
        {
            switch(choice)
            {
                // The Singleton gives the same engine every time, and startNewGame() resets it,
                // so the player can choose New Game as many times as they like.
                case MenuChoice::NewGame:
                {
                    string detectiveName = readDetectiveName();

                    GameEngine& game = GameEngine::getInstance();
                    game.setScoreBoard(&scoreBoard);
                    game.startNewGame(detectiveName);
                    game.run();
                    break;
                }

                case MenuChoice::LeaderScoreBoard:
                    scoreBoard.displayAll();
                    break;

                case MenuChoice::About:
                    displayTextFile("about.txt");
                    break;

                case MenuChoice::Rules:
                {
                    GameRules rules;
                    rules.displayRules();
                    break;
                }

                case MenuChoice::Exit:
                    gameState = GameState::Exit;
                    cout << endl << "Exiting Game..." << endl;
                    break;

                default:
                    cout << endl << "Invalid choice!" << endl;
            }
        }
        catch(FileException& error)
        {
            cout << endl << "File error: " << error.getMessage() << endl;
            cout << "Please check the data files and try again." << endl;
        }
        catch(InvalidPositionException& error)
        {
            cout << endl << "Invalid position: " << error.getMessage() << endl;
        }
        catch(SlotFilledException& error)
        {
            cout << endl << "Slot already filled: " << error.getMessage() << endl;
        }
        catch(WordCompleteException& error)
        {
            cout << endl << "Word already complete: " << error.getMessage() << endl;
        }
        catch(WordSolvedException& error)
        {
            cout << endl << "Word already solved: " << error.getMessage() << endl;
        }
        catch(InvalidWordException& error)
        {
            cout << endl << "Invalid word: " << error.getMessage() << endl;
        }
        catch(RackFullException& error)
        {
            cout << endl << "Rack full: " << error.getMessage() << endl;
        }
        catch(RackEmptyException& error)
        {
            cout << endl << "Rack empty: " << error.getMessage() << endl;
        }
        catch(InvalidAccusationException& error)
        {
            cout << endl << "Invalid accusation: " << error.getMessage() << endl;
        }
        catch(GameException& error)
        {
            // any other game error
            cout << endl << "Error: " << error.getMessage() << endl;
        }
    }

    // free the singleton before the program ends
    GameEngine::releaseInstance();

    system("pause");
    return 0;
}
