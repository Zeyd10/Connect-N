#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

const int AssignedMaxRows = 14;
const int AssignedMaxCols = 14;
const int Total_Players = 2;
const char DefaultFill = '*';

vector<vector<char>> Board(AssignedMaxRows, vector<char>(AssignedMaxCols));

int move_next[AssignedMaxCols] = {0};

string Names[Total_Players];
char player_at[Total_Players] = {'o', 'x'};

int Turn_Shift = 0;

int End_Env = 0;

int Rows = 6;

int Columns = 7;

int connectivity_limits = 4;

int Menu()
{
    int Choice;
    do
    {
        cout << "1. Play" << endl
             << "2. Save Game" << endl
             << "3. Load Game" << endl
             << "4. Exit" << endl
             << "Enter Your Choice (1 - 4): ";
        cin >> Choice;
    } while (Choice < 1 || Choice > 4);
    return Choice;
}

void initNewGame()
{
    cout << " Rows here  :  ";
    cin >> Rows;
    if (Rows < 3)
    {
        do
        {
            cout << "Error!   Limits (The minimum amount allowed is 3): ";
            cin >> Rows;
        } while (Rows < 3);
    }
    cout << "Columns here :  ";
    cin >> Columns;
    if (Columns < 3)
    {
        do
        {
            cout << "Error!   Limits (The minimum amount allowed is 3): ";
            cin >> Columns;
        } while (Columns < 3);
    }
    cout << "Connectivity Limit? ";
    cin >> connectivity_limits;
    if (Rows > Columns)
    {
        do
        {
            cout << "Error. Limits Crossed (The minimum amount allowed is " << Columns << ") : ";
            cin >> connectivity_limits;
        } while (connectivity_limits < Columns);
    }
    if (Columns > Rows)
    {
        do
        {
            cout << "Error. Limits Crossed ((The minimum amount allowed is " << Rows << ") : ";
            cin >> connectivity_limits;
        } while (connectivity_limits < Rows);
    }
    cout << "Player 1 : ";
    cin >> Names[0];
    cout << "Player 2 : ? ";
    cin >> Names[1];

    for (int r = 0; r < AssignedMaxRows; r++)
        for (int c = 0; c < AssignedMaxCols; c++)
            Board[r][c] = DefaultFill;
}

bool ColMatch(int row, int col, char playerMark, int connectivity_limits)
{
    int counter = 0;
    for (int i = col; i < Columns && Board[row][i] == playerMark; i++)
    {
        counter++;
        if (counter == connectivity_limits)
        {
            return true;
        }
    }
    counter = 0;
    for (int i = col; i >= 0 && Board[row][i] == playerMark; i--)
    {
        counter++;
        if (counter == connectivity_limits)
        {
            return true;
        }
    }
    return false;
}

bool RowMatch(int row, int col, char playerMark, int connectivity_limits)
{
    int counter = 0;
    for (int i = row; i >= 0 && Board[i][col] == playerMark; i--)
    {
        counter++;
        if (counter == connectivity_limits)
        {
            return true;
        }
    }
    counter = 0;
    for (int i = row; i < Rows && Board[i][col] == playerMark; i++)
    {
        counter++;
        if (counter == connectivity_limits)
        {
            return true;
        }
    }
    return false;
}

bool Diagonal(int row, int col, char playerMark, int connectivity_limits)
{
    int counter = 0;
    int i = row;
    int j = col;
    while (i < Rows && j < Columns && Board[i][j] == playerMark)
    {
        counter++;
        if (counter == connectivity_limits)
        {
            return true;
        }
        i++;
        j++;
    }
    counter = 0;
    i = row;
    j = col;
    while (i < Rows && j >= 0 && Board[i][j] == playerMark)
    {
        counter++;
        if (counter == connectivity_limits)
        {
            return true;
        }
        i++;
        j--;
    }
    counter = 0;
    i = row;
    j = col;
    while (i >= 0 && j < Columns && Board[i][j] == playerMark)
    {
        counter++;
        if (counter == connectivity_limits)
        {
            return true;
        }
        i--;
        j++;
    }
    counter = 0;
    i = row;
    j = col;
    while (i >= 0 && j >= 0 && Board[i][j] == playerMark)
    {
        counter++;
        if (counter == connectivity_limits)
        {
            return true;
        }
        i--;
        j--;
    }
    return false;
}

bool GameisOn()
{
    return End_Env == 0;
}

bool Moves(int Col)
{
    int R = move_next[Col];
    if (R >= Rows)
        return false;
    Board[R][Col] = player_at[Turn_Shift];
    if (ColMatch(R, Col, player_at[Turn_Shift], connectivity_limits) ||
        RowMatch(R, Col, player_at[Turn_Shift], connectivity_limits) ||
        Diagonal(R, Col, player_at[Turn_Shift], connectivity_limits))
    {
        End_Env = 1;
        cout << "-------> " << Names[Turn_Shift] << " WIN!" << endl;
    }
    if (move_next[Col] == Rows * Columns)
    {
        End_Env = 2;
        cout << "DRAW!" << endl;
    }
    if (!GameisOn())
    {
        Turn_Shift = (Turn_Shift + 1) % Total_Players;
    }
    move_next[Col]++;
    return true;
}

bool Save(const string &File_loc)
{
    ofstream saveFile(File_loc);
    if (!saveFile.is_open())
    {
        cout << "Error Saving File.";
        return false;
    }
    saveFile << Rows << " " << Columns << " " << connectivity_limits << endl;
    saveFile << Names[0] << " " << Names[1] << endl;

    for (int i = 0; i < Rows; i++)
    {
        for (int j = 0; j < Columns; j++)
        {
            saveFile << Board[i][j] << " ";
        }
        saveFile << endl;
    }
    saveFile << Turn_Shift << " " << End_Env << endl;
    saveFile.close();
    cout << "Game Saved." << endl;
    return true;
}

bool Load(const string &File_loc)
{
    ifstream loadFile(File_loc);
    if (!loadFile.is_open())
    {
        cout << "Error Loading File.";
        return false;
    }
    loadFile >> Rows >> Columns >> connectivity_limits;
    loadFile >> Names[0] >> Names[1];
    for (int i = 0; i < Rows; i++)
    {
        for (int j = 0; j < Columns; j++)
        {
            loadFile >> Board[i][j];
        }
    }
    loadFile >> Turn_Shift >> End_Env;
    loadFile.close();
    return true;
}

void Plot()
{
    for (int c = 0; c < Columns; c++)
        cout << "_________";
    cout << endl;
    for (int c = 0; c < Columns; c++)
        cout << "\t" << c;
    cout << endl;
    for (int c = 0; c < Columns; c++)
        cout << "_________";

    cout << endl;

    for (int r = Rows - 1; r >= 0; r--)
    {
        cout << "| " << r << " |\t";
        for (int c = 0; c < Columns; c++)
            cout << Board[r][c] << "\t";
        cout << endl
             << "|   |" << endl;
    }

    for (int c = 0; c < Columns; c++)
        cout << "_________";
    cout << endl;

    if (GameisOn())
        cout << endl
             << "\tPlayer:" << Names[Turn_Shift]
             << "("
             << player_at[Turn_Shift] << ")"
             << " placing " << endl;
}

void Play()
{
    int Move;
    do
    {
        Plot();
        cout << "\tENTER -1 To  MAIN MENU" << endl;
        cout << "\tEnter  Move ? (0 - " << Columns - 1 << "): ";
        cin >> Move;
        if (Move < 0)
        {
            break;
        }
        else if (Move > Rows)
        {
            cout << "\tCrossed Limits  Enter Move Again : ";
            cin >> Move;
        }
        if (Moves(Move) && GameisOn())
        {
            Turn_Shift = (Turn_Shift + 1) % Total_Players;
        }
    } while (GameisOn());
}

int main()
{
    int Choice;
    bool load_error = true;
    for (int i = 0; i < AssignedMaxCols; i++)
        move_next[i] = 0;
    do
    {
        Choice = Menu();
        switch (Choice)
        {
        case 1:
            if (load_error)
            {
                initNewGame();
                load_error = false;
            }
            Play();
            break;
        case 2:
            if (load_error)
            {
                cout << "No record found (Did the game ever started)" << endl;
            }
            else
            {
                string where_to_save;
                cout << "Location To save Game: ";
                cin >> where_to_save;
                Save(where_to_save);
            }
            break;
        case 3:
            string load_From;
            cout << "Location From where to  load File : ";
            cin >> load_From;
            if (Load(load_From))
            {
                Play();
            }
            break;
        }
    } while (Choice != 4);
    return 0;
}