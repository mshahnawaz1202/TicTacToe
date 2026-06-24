#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

char board[3][3];
map<string, int> scores;

string player1, player2;

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void initializeBoard()
{
    char num = '1';

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            board[i][j] = num++;
        }
    }
}

void displayBoard()
{
    cout << "\n";
    cout << "=================================\n";
    cout << "          TIC TAC TOE\n";
    cout << "=================================\n\n";

    cout << "     ┌───┬───┬───┐\n";

    for (int i = 0; i < 3; i++)
    {
        cout << "     │ ";

        for (int j = 0; j < 3; j++)
        {
            cout << board[i][j] << " │ ";
        }

        cout << "\n";

        if (i < 2)
            cout << "     ├───┼───┼───┤\n";
    }

    cout << "     └───┴───┴───┘\n\n";
}

void loadScores()
{
    ifstream file("scores.txt");

    if (!file)
        return;

    string name;
    int score;

    while (file >> name >> score)
    {
        scores[name] = score;
    }

    file.close();
}

void saveScores()
{
    ofstream file("scores.txt");

    for (auto player : scores)
    {
        file << player.first << " "
             << player.second << endl;
    }

    file.close();
}

void saveHistory(string result)
{
    ofstream file("history.txt", ios::app);

    file << result << endl;

    file.close();
}

void updateScore(string winner)
{
    scores[winner]++;
    saveScores();
}

bool makeMove(int choice, char symbol)
{
    if (choice < 1 || choice > 9)
        return false;

    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    if (board[row][col] == 'X' || board[row][col] == 'O')
        return false;

    board[row][col] = symbol;
    return true;
}

bool checkWin(char player)
{
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == player &&
            board[i][1] == player &&
            board[i][2] == player)
            return true;

        if (board[0][i] == player &&
            board[1][i] == player &&
            board[2][i] == player)
            return true;
    }

    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player)
        return true;

    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player)
        return true;

    return false;
}

bool checkDraw()
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] != 'X' &&
                board[i][j] != 'O')
                return false;
        }
    }

    return true;
}

void showLeaderboard()
{
    clearScreen();

    cout << "\n========== LEADERBOARD ==========\n\n";

    for (auto player : scores)
    {
        cout << left
             << setw(20)
             << player.first
             << "Score: "
             << player.second
             << endl;
    }

    cout << "\n=================================\n";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void showHighestScorer()
{
    clearScreen();

    if (scores.empty())
    {
        cout << "No score data available.\n";
        cin.get();
        return;
    }

    string bestPlayer;
    int highest = -1;

    for (auto player : scores)
    {
        if (player.second > highest)
        {
            highest = player.second;
            bestPlayer = player.first;
        }
    }

    cout << "\n========= HIGHEST SCORER =========\n\n";
    cout << "Player : " << bestPlayer << endl;
    cout << "Score  : " << highest << endl;
    cout << "\n==================================\n";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void showHistory()
{
    clearScreen();

    ifstream file("history.txt");

    string line;

    cout << "\n=========== HISTORY =============\n\n";

    while (getline(file, line))
    {
        cout << line << endl;
    }

    cout << "\n=================================\n";

    file.close();

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void playGame()
{
    initializeBoard();

    cout << "Enter Player 1 Name (X): ";
    getline(cin, player1);

    cout << "Enter Player 2 Name (O): ";
    getline(cin, player2);

    if (scores.find(player1) == scores.end())
        scores[player1] = 0;

    if (scores.find(player2) == scores.end())
        scores[player2] = 0;

    char currentPlayer = 'X';

    while (true)
    {
        clearScreen();

        cout << "Player X : " << player1 << endl;
        cout << "Player O : " << player2 << endl;

        displayBoard();

        int choice;

        cout << "Player "
             << currentPlayer
             << " Turn (1-9): ";

        cin >> choice;

        while (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Invalid input. Enter again: ";
            cin >> choice;
        }

        if (!makeMove(choice, currentPlayer))
        {
            cout << "\nInvalid Move!";
            cin.ignore();
            cin.get();
            continue;
        }

        if (checkWin(currentPlayer))
        {
            clearScreen();
            displayBoard();

            string winner;

            if (currentPlayer == 'X')
                winner = player1;
            else
                winner = player2;

            cout << "\nWinner: " << winner << endl;

            updateScore(winner);

            string loser =
                (winner == player1)
                ? player2
                : player1;

            saveHistory(
                winner +
                " defeated " +
                loser
            );

            cin.ignore();
            cin.get();
            break;
        }

        if (checkDraw())
        {
            clearScreen();
            displayBoard();

            cout << "\nGame Draw!\n";

            saveHistory(
                "Draw : " +
                player1 +
                " vs " +
                player2
            );

            cin.ignore();
            cin.get();
            break;
        }

        currentPlayer =
            (currentPlayer == 'X')
            ? 'O'
            : 'X';
    }
}

int main()
{
    loadScores();

    int choice;

    do
    {
        clearScreen();

        cout << "=================================\n";
        cout << "      TIC TAC TOE SYSTEM\n";
        cout << "=================================\n\n";

        cout << "1. Play Game\n";
        cout << "2. Leaderboard\n";
        cout << "3. Highest Scorer\n";
        cout << "4. Match History\n";
        cout << "5. Exit\n\n";

        cout << "Enter Choice: ";
        cin >> choice;

        cin.ignore();

        switch (choice)
        {
        case 1:
            playGame();
            break;

        case 2:
            showLeaderboard();
            break;

        case 3:
            showHighestScorer();
            break;

        case 4:
            showHistory();
            break;

        case 5:
            cout << "\nThank You For Playing!\n";
            break;

        default:
            cout << "\nInvalid Choice!";
            cin.get();
        }

    } while (choice != 5);

    return 0;
}