#include <stdio.h>
#include <stdlib.h>

#define SIZE 3

char board[SIZE][SIZE];
int player1Wins = 0, player2Wins = 0, computerWins = 0;
int mode;

// ---------- Part 1: Setup & Initialization ----------
void printTitle() {
    printf("=====================================\n");
    printf("         TIC  TAC  TOE  GAME         \n");
    printf("=====================================\n");
    printf("      Player 1 = X   Player 2/PC = O \n\n");
}

void resetBoard() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = ' ';
}

void resetScores() {
    player1Wins = player2Wins = computerWins = 0;
}

void printScoreboard() {
    printf("\nCurrent Scores:\n");
    printf("Player 1 Wins: %d\n", player1Wins);
    printf("Player 2 Wins: %d\n", player2Wins);
    printf("Computer Wins: %d\n\n", computerWins);
}

void chooseMode() {
    printf("Choose Mode:\n");
    printf("1. Player vs Player\n");
    printf("2. Player vs Computer\n");
    printf("Enter your choice: ");
    scanf("%d", &mode);
}

// ---------- Part 2: Board Management ----------
void printSeparator() {
    printf("---|---|---\n");
}

void printCell(int row, int col, int showNumbers) {
    int cellNum = row * SIZE + col + 1;
    if (board[row][col] == ' ' && showNumbers)
        printf(" %d ", cellNum);
    else
        printf(" %c ", board[row][col] == ' ' ? ' ' : board[row][col]);
}

void displayBoard(int showNumbers) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printCell(i, j, showNumbers);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) printSeparator();
    }
    printf("\n");
}

// ---------- Part 3: Moves & Validation ----------
int isValidMoveNum(int move) {
    if (move < 1 || move > 9) return 0;
    int row = (move - 1) / SIZE;
    int col = (move - 1) % SIZE;
    return (board[row][col] == ' ');
}

void makeMove(int move, char symbol) {
    int row = (move - 1) / SIZE;
    int col = (move - 1) % SIZE;
    board[row][col] = symbol;
}

void playerMove(char symbol) {
    int move;
    do {
        printf("Enter position (1-9): ");
        scanf("%d", &move);
    } while (!isValidMoveNum(move));
    makeMove(move, symbol);
}

// ---------- Part 4: Game Logic ----------
int checkWin(char symbol) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) return 1;
        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol) return 1;
    }
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) return 1;
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) return 1;
    return 0;
}

int checkDraw() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ') return 0;
    return 1;
}

void computerMove(char comp, char player) {
    for (int m = 1; m <= 9; m++) {
        if (isValidMoveNum(m)) {
            makeMove(m, comp);
            if (checkWin(comp)) return;
            makeMove(m, ' ');
        }
    }
    for (int m = 1; m <= 9; m++) {
        if (isValidMoveNum(m)) {
            makeMove(m, player);
            if (checkWin(player)) {
                makeMove(m, comp);
                return;
            }
            makeMove(m, ' ');
        }
    }
    for (int m = 1; m <= 9; m++) {
        if (isValidMoveNum(m)) {
            makeMove(m, comp);
            return;
        }
    }
}

// ---------- Part 5: Game Flow & Scoreboard ----------
void playGame() {
    resetBoard();
    char current = 'X';
    int gameOver = 0;

    displayBoard(1);

    while (!gameOver) {
        if (mode == 1) {
            printf("Player %c's turn\n", current);
            playerMove(current);
        } else {
            if (current == 'X') {
                printf("Player's turn (X)\n");
                playerMove('X');
            } else {
                printf("Computer's turn (O)\n");
                computerMove('O', 'X');
            }
        }

        displayBoard(0);

        if (checkWin(current)) {
            if (mode == 1) {
                if (current == 'X') {
                    printf("Player 1 (X) wins!\n");
                    player1Wins++;
                } else {
                    printf("Player 2 (O) wins!\n");
                    player2Wins++;
                }
            } else {
                if (current == 'X') {
                    printf("Player wins!\n");
                    player1Wins++;
                } else {
                    printf("Computer wins!\n");
                    computerWins++;
                }
            }
            gameOver = 1;
        } else if (checkDraw()) {
            printf("It's a draw!\n");
            gameOver = 1;
        }

        current = (current == 'X') ? 'O' : 'X';
    }
}

int main() {
    char again;

    printTitle();
    resetScores();
    chooseMode();

    do {
        if (mode == 1 || mode == 2) {
            playGame();
        } else {
            printf("Invalid choice!\n");
            break;
        }

        printScoreboard();

        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &again);

    } while (again == 'y' || again == 'Y');

    printf("\nFinal Scores:\n");
    printScoreboard();

    return 0;
}
