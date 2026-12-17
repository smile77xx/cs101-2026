#include <iostream>
#include <sstream>
#include <string>
using namespace std;

class TicTacToe {
private:
    char board[9];
    int player;
    int moves;

    void displayBoard() const {
        cout << "\n-- Tic Tac Toe -- CSIE@CGU\n";
        cout << "Player 1 (X) - Player 2 (O)\n\n";

        for (int i = 0; i < 9; i += 3) {
            cout << "   |   |   \n";
            cout << ' ' << board[i] << " | "
                 << board[i + 1] << " | "
                 << board[i + 2] << '\n';
            cout << "   |   |   \n";

            if (i < 6) {
                cout << "---+---+---\n";
            }
        }

        cout << '\n';
    }

    bool makeMove(int position) {
        if (position < 1 || position > 9) {
            return false;
        }

        int index = position - 1;

        if (board[index] == 'X' || board[index] == 'O') {
            return false;
        }

        board[index] = (player == 1) ? 'X' : 'O';
        ++moves;

        return true;
    }

    bool checkWin() const {
        const int lines[8][3] = {
            {0, 1, 2},
            {3, 4, 5},
            {6, 7, 8},
            {0, 3, 6},
            {1, 4, 7},
            {2, 5, 8},
            {0, 4, 8},
            {2, 4, 6}
        };

        for (int i = 0; i < 8; ++i) {
            char a = board[lines[i][0]];

            if (a == board[lines[i][1]] &&
                a == board[lines[i][2]]) {
                return true;
            }
        }

        return false;
    }

public:
    TicTacToe() : player(1), moves(0) {
        for (int i = 0; i < 9; ++i) {
            board[i] = '1' + i;
        }
    }

    void play() {
        displayBoard();

        while (true) {
            cout << "Player " << player
                 << ", 請輸入 [1-9] 的數字: ";

            string input;

            if (!getline(cin, input)) {
                return;
            }

            istringstream parser(input);
            int position;
            char extra;

            if (!(parser >> position) ||
                (parser >> extra) ||
                !makeMove(position)) {
                cout << "請重新輸入下一步\n";
                continue;
            }

            displayBoard();

            if (checkWin()) {
                cout << "==>Player "
                     << player << " win\n";
                break;
            }

            if (moves == 9) {
                cout << "==>Game draw\n";
                break;
            }

            player = 3 - player;
        }
    }
};

int main() {
    TicTacToe game;
    game.play();

    return 0;
}
