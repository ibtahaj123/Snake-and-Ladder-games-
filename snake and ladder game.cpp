#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// ANSI Color Codes
const string RESET         = "\033[0m";
const string BOLD          = "\033[1m";
const string P1_COLOR      = "\033[91m"; // Bright Red for Player 1
const string P2_COLOR      = "\033[92m"; // Bright Green for Player 2
const string LADDER_COLOR  = "\033[96m"; // Bright Cyan for Ladders
const string SNAKE_COLOR   = "\033[93m"; // Bright Yellow for Snakes
const string INTERFERE_CLR = "\033[95m"; // Bright Magenta for Interference

struct player {
    string name;
    int position;
    int turns;
    bool unlocked;
    string color;
};

void board_print(int board[], player p1, player p2) {
    cout << "\n----------------------------------------------------------------------------------------------------------------------------\n";
    for (int row = 9; row >= 0; row--) {
        for (int col = 0; col < 10; col++) {
            int sq;
            if (row % 2 == 0) {
                sq = row * 10 + col + 1;
            } else {
                sq = row * 10 + (10 - col);
            }

            cout << "| ";
            if (p1.position == sq && p2.position == sq) {
                cout << "\033[95m[P1&P2]  \033[0m";
            } else if (p1.position == sq) {
                cout << "\033[91m[ P1 ]    \033[0m";
            } else if (p2.position == sq) {
                cout << "\033[92m[ P2 ]    \033[0m";
            } else if (board[sq] > sq) {
                cout << "\033[96m" << sq << " L->" << board[sq] << "  \033[0m";
            } else if (board[sq] < sq) {
                cout << "\033[93m" << sq << " S->" << board[sq] << "  \033[0m";
            } else {
                if (sq == 100) {
                    cout << "100       ";
                } else if (sq >= 10) {
                    cout << sq << "        ";
                } else {
                    cout << sq << "         ";
                }
            }
        }
        cout << "|\n----------------------------------------------------------------------------------------------------------------------------\n";
    }
}

// Donon players ki baari chalane wala aik hi clean function
void playTurn(player &p, int board[]) {
    cout << "\nPress Enter to roll dice...";
    cin.get();

    int dice = (rand() % 6) + 1;
    p.turns++;
    cout << endl << "--- " << p.name << " (" << p.color << ") rolled: " << dice << " ---" << endl;

    if (!p.unlocked) {
        if (dice == 6) {
            p.unlocked = true;
            p.position = 1;
            cout << "Open: Yes (Position 1)" << endl;
        } else {
            cout << "Open: No" << endl;
        }
        return;
    }

    int nextPos = p.position + dice;
    if (nextPos <= 100) {
        if (board[nextPos] > nextPos) {
            cout << "Ladder! " << board[nextPos] << endl;
        } else if (board[nextPos] < nextPos) {
            cout << "Snake! " << board[nextPos] << endl;
        }
        p.position = board[nextPos];
        cout << "Current position: " << p.position << endl;
    } else {
        cout << p.name << " needs exact number to reach 100." << endl;
    }
}

int main() {
    srand(time(0));

    player p1;
    cout << "enter player 1 name " << endl;
    cin >> p1.name;
    cin.ignore();

    player p2;
    cout << "enter player 2 name " << endl;
    cin >> p2.name;
    cin.ignore();

    int board[101];
    for (int i = 0; i < 101; i++) {
        board[i] = i;
    }

    // Ladders
     board[4] = 25;
    board[13] = 46;
    board[33] = 49;
    board[42] = 63;
    board[50] = 69;
    board[62] = 81;
    board[74] = 92;

    // Snakes
     board[27] = 5;
    board[40] = 3;
    board[43] = 18;
    board[54] = 31;
    board[66] = 45;
    board[89] = 53;
    board[99] = 41;

    p1.position = 0;
    p2.position = 0;
    p1.turns = 0;
    p2.turns = 0;
    p1.unlocked = false;
    p2.unlocked = false;
    p1.color = "red";
    p2.color = "green";

    cout << "\nLegend: "
         << "\033[91m[ P1 ]\033[0m = " << p1.name
         << " | \033[92m[ P2 ]\033[0m = " << p2.name
         << " | \033[96mL->\033[0m = Ladder"
         << " | \033[93mS->\033[0m = Snake"
         << " | \033[95m[P1&P2]\033[0m = Both \n\n";

    board_print(board, p1, p2);

    int turn = 1;

    while (p1.position < 100 && p2.position < 100) {
        if (turn == 1) {
            playTurn(p1, board);
            turn = 2;
        } else {
            playTurn(p2, board);
            turn = 1;
        }
        board_print(board, p1, p2);
    }

    if (p1.position == 100) {
        cout << endl << "Winner is player 1 " << p1.name << " in " << p1.turns << " turns!" << endl;
    } else if (p2.position == 100) {
        cout << endl << "Winner is player 2 " << p2.name << " in " << p2.turns << " turns!" << endl;
    }

}


