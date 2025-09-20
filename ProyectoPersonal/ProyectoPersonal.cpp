#include <iostream>
using namespace std;

char board[3][3];
char currentPlayer;

void initializeBoard() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = ' ';
}

void printBoard() {
    cout << "  0 1 2\n";
    for (int i = 0; i < 3; i++) {
        cout << i << " ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j];
            if (j < 2) cout << "|";
        }
        cout << endl;
        if (i < 2) cout << "  -+-+-\n";
    }
}

bool isWinner() {
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == currentPlayer && board[i][1] == currentPlayer && board[i][2] == currentPlayer)
            return true;
        if (board[0][i] == currentPlayer && board[1][i] == currentPlayer && board[2][i] == currentPlayer)
            return true;
    }
    // Check diagonals
    if (board[0][0] == currentPlayer && board[1][1] == currentPlayer && board[2][2] == currentPlayer)
        return true;
    if (board[0][2] == currentPlayer && board[1][1] == currentPlayer && board[2][0] == currentPlayer)
        return true;

    return false;
}

bool isBoardFull() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ')
                return false;
    return true;
}

void switchPlayer() {
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
}

int main() {
    initializeBoard();
    currentPlayer = 'X';
    int row, col;

    while (true) {
        printBoard();
        cout << "Turno del jugador " << currentPlayer << ". Ingresa fila y columna (0-2): ";
        cin >> row >> col;

        if (row < 0 || row > 2 || col < 0 || col > 2) {
            cout << "Posición inválida, intenta de nuevo.\n";
            continue;
        }
        if (board[row][col] != ' ') {
            cout << "Casilla ocupada, elige otra.\n";

            continue;
        }

        board[row][col] = currentPlayer;

        if (isWinner()) {
            printBoard();
            cout << "Jugador " << currentPlayer << " gana!\n";
            break;
        }
        if (isBoardFull()) {
            printBoard();
            cout << "Empate!\n";
            break;
        }
        switchPlayer();
    }
    return 0;
}
