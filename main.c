#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BOARD_SIZE 10

char checkBox(char board[BOARD_SIZE][BOARD_SIZE], int i, int j) {
    char boxValue = board[i][j];
    int live = 0;

    // Row below
    if (i + 1 < BOARD_SIZE && j >= 0 && j < BOARD_SIZE) {
        if (board[i + 1][j] == '#') live++;
        if (j + 1 < BOARD_SIZE && board[i + 1][j + 1] == '#') live++;
        if (j - 1 >= 0 && board[i + 1][j - 1] == '#') live++;
    }

    // Row above
    if (i - 1 >= 0 && j >= 0 && j < BOARD_SIZE) {
        if (board[i - 1][j] == '#') live++;
        if (j + 1 < BOARD_SIZE && board[i - 1][j + 1] == '#') live++;
        if (j - 1 >= 0 && board[i - 1][j - 1] == '#') live++;
    }

    // Row inline
    if (j + 1 < BOARD_SIZE && board[i][j + 1] == '#') live++;
    if (j - 1 >= 0 && board[i][j - 1] == '#') live++;

    // Apply Game of Life rules
    if (boxValue == '#') {
        if (live < 2 || live > 3) return ' ';
        else return '#';
    } else {
        if (live == 3) return '#';
        else return ' ';
    }
}

int main() {

    char board[BOARD_SIZE][BOARD_SIZE];
    char next[BOARD_SIZE][BOARD_SIZE];
    int cycle = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = ' ';
        }
    }

    // Flying machine
    // board[1][2] = '#';
    // board[2][3] = '#';
    // board[3][1] = '#';
    // board[3][2] = '#';
    // board[3][3] = '#';

    // Spinning thingy maigy
    // board[4][3] = '#';
    // board[4][4] = '#';
    // board[4][5] = '#';

    while (1) {
        // Compute next state
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                next[i][j] = checkBox(board, i, j);
            }
        }

        // Copy next to current
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                board[i][j] = next[i][j];
            }
        }

        // Output
        system("clear");
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                printf("%c", board[i][j]);
            }
            printf("\n");
        }

        printf("Cycle: %i\n", cycle++);
        usleep(100000);
    }

    return 0;
}
