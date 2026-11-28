#include "heist.h"
#include <cstdlib>
#include <ctime>

int main()
{
    GameState gameState = GameState::Menu;

    // rand() is used to pick the culprit, so we seed it once with the current time
    srand((unsigned int)time(0));

    cout << "Welcome to THE LOCKER HEIST!" << endl;
    cout << "A mysterious theft has taken place at a wealthy owner's cottage." << endl;
    cout << "Your job is to investigate and identify the culprit." << endl;

    while(gameState != GameState::Exit)
    {
        displayMainMenu();
        int input = readNumber();

        MenuChoice choice = static_cast<MenuChoice>(input);

        switch(choice)
        {
            // PHASE 5 - starts the game through the GameEngine
            case MenuChoice::NewGame:
            {
                // every error thrown anywhere in the game ends up here
                try
                {
                    string detectiveName = readDetectiveName();

                    GameEngine game(detectiveName);
                    game.run();
                }
                catch(GameException& error)
                {
                    cout << endl << "Error: " << error.getMessage() << endl;
                    cout << "The game could not continue. Returning to the main menu." << endl;
                }

                break;
            }

            // PHASE 7 - placeholder: will read and show leader/scoreBoard.txt
            case MenuChoice::LeaderScoreBoard:
                cout << endl << "Leaderboard is not available yet." << endl;
                break;

            // PHASE 7 - placeholder: will read and show about.txt
            case MenuChoice::About:
                cout << endl << "THE LOCKER HEIST is a detective mystery game." << endl;
                break;

            // PHASE 7 - placeholder: will read and show rules.txt
            case MenuChoice::Rules:
                cout << endl << "Game rules will be added soon." << endl;
                break;

            // PHASE 1 - done
            case MenuChoice::Exit:
                gameState = GameState::Exit;
                cout << endl << "Exiting Game..." << endl;
                break;

            default:
                cout << endl << "Invalid choice!" << endl;
        }
    }

    return 0;
}