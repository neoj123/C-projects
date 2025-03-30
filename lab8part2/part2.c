#include <stdio.h>
#include <stdbool.h>
#include "lab8part2.h"

#define ROWS 26
#define COLS 26
#define EMPTY 'U'
#define BLACK 'B'
#define WHITE 'W'

void boardDimensions(int* dimensions) {

    printf("Enter the board dimension: ");
    scanf("%d", dimensions);

}

void initializeBoard(char board[][COLS], int n) {

    int middleTopLeft = n / 2 - 1;
    int middleBottomRight = middleTopLeft + 1;

    // puts in middle pieces
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if ((i == middleTopLeft && j == middleTopLeft) || (i == middleBottomRight && j == middleBottomRight)) {
                board[i][j] = WHITE;
            } else if ((i == middleBottomRight && j == middleTopLeft) || (i == middleTopLeft && j == middleBottomRight)) {
                board[i][j] = BLACK;
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

void printBoard(char board[][COLS], int n) {
    // prints first row of headers
    printf("  ");
    for (int i = 0; i < n; i++){
        printf("%c", i + 'a');
    }
    printf("\n");
    // prints row with header
    for (int i = 0; i < n; i++){
        printf("%c ", i + 'a');
        for (int j = 0; j < n; j++){
            printf("%c", board[i][j]);
        }

        printf("\n");
    }
}

bool positionInBounds(int n, int row, int col) {
    bool inBounds = false;
    if ((row >= 0 && row < n && col >= 0 && col < n) == true){
        inBounds = true;
    }
    return inBounds;
}

bool checkLegalInDirection(char board[][COLS], int n, int row, int col, char color, int deltaRow, int deltaCol) {
    int rowCheck = row + deltaRow;
    int colCheck = col + deltaCol;
    char opponent = '\0';
    if (color == WHITE) {
        opponent = BLACK;
    } else {
        opponent = WHITE;
    }

    // checks if square is in bounds and has an opponents tile, if not, code will end and return false
    if (!positionInBounds(n, rowCheck, colCheck) || board[rowCheck][colCheck] != opponent) {
        return false;
    }
    
    // continues in direction if previous if statement is not true
    rowCheck += deltaRow;
    colCheck += deltaCol;
    // according to reversi game, will convert all opponent pieces between piece and empty spot
    while (positionInBounds(n, rowCheck, colCheck)) {
        // if spot in direction is empty ends function
        if (board[rowCheck][colCheck] == EMPTY){
            return false;
        }
        // if piece is same colour, returns true
        if (board[rowCheck][colCheck] == color){
            return true;
        }

        rowCheck += deltaRow;
        colCheck += deltaCol;

    }

    return false;
}

bool isMoveLegal(char board[][COLS], int n, int row, int col, char color) {

    // checks if move is legal by checking all directions

    for (int i = -1; i <= 1; i++){
        for (int j = -1; j <= 1; j++){
            // automoves on if row and col direction are both 0
            if (i == 0 && j == 0){
                continue;
            }
            // returns true using checklegalindirection function
            if (checkLegalInDirection(board, n, row, col, color, i, j)){
                return true;
            }

        }
    }
    return false;
}

void flipDirection(char board[][COLS], int n, int row, int col, char color, int deltaRow, int deltaCol) {
    int rowCheck = row + deltaRow;
    int colCheck = col + deltaCol;


    // continues checking pieces while it's the opponents colour and in bounds
    while (positionInBounds(n, rowCheck, colCheck) && board[rowCheck][colCheck] != color) {
        board[rowCheck][colCheck] = color;
        rowCheck += deltaRow;
        colCheck += deltaCol;
    }
}

void setOtherPlayerColor(char currPlayer, char *otherPlayer){
    if (currPlayer == BLACK) {
        *otherPlayer = WHITE;
    } else {
        *otherPlayer = BLACK;
    }
}

int numPiecesFlipped(char board[][COLS], int n, int row, int col, char color, int deltaRow, int deltaCol) {
    // very similar code to flipDirection
    // instead of flipping piece, racks up a counter
    int rowCheck = row + deltaRow, colCheck = col + deltaCol;
    int counter = 0;

    while (positionInBounds(n, rowCheck, colCheck) && board[rowCheck][colCheck] != color) {
        counter++;
        rowCheck += deltaRow;
        colCheck += deltaCol;
    }
    return counter;
}

int totalPiecesFlips(char board[][COLS], int n, int row, int col, char color) {
    // checks for total pieces flipped in all 8 directions
    int totalPieces = 0;
    for (int i = -1; i <= 1; i++){
        for (int j = -1; j <= 1; j++){
            if (i == 0 && j == 0) {
                continue;
            }
            // uses numPiecesFlipped
            if (checkLegalInDirection(board, n, row, col, color, i, j)){
                totalPieces += numPiecesFlipped(board, n, row, col, color, i, j);
            }
        }
    }
    return totalPieces;
}

bool legalMoveLeft(char board[][COLS], int n, char color) {
    // checks if there are any legal moves left
    bool legalMoveLeft = false;
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (board[i][j] == EMPTY && isMoveLegal(board, n, i, j, color)){
                legalMoveLeft = true;
            }
        }
    }
    return legalMoveLeft;
}

void bestComputerMove(char board[][COLS], int n, char color, int *moveRow, int *moveCol) {
    // set to -1 for error checking
    int bestScore = -1;
    bool bestMoveFound = false;
    // using for loop in this manner means lowest row takes priority then lowest col
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (board[i][j] == EMPTY && isMoveLegal(board, n, i, j, color)) {
                int score = totalPiecesFlips(board, n, i, j, color);
                if (score > bestScore || (!bestMoveFound)) {
                    bestScore = score;
                    // using pointers to change value of computers move in main
                    *moveRow = i;
                    *moveCol = j;
                    bestMoveFound = true;
                }
            }
        }
    }
}

void countPieces(char board[][COLS], int n, int *numBlackPieces, int *numWhitePieces) {
    // uses pointers to change value in main
    *numBlackPieces = 0;
    *numWhitePieces = 0;
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (board[i][j] == BLACK){
                (*numBlackPieces)++;
            }
            else if (board[i][j] == WHITE){
                (*numWhitePieces)++;
            }
        }
    }
}

bool boardIsFull(char board[][COLS], int n) {
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (board[i][j] == EMPTY){
                // if any spot is empty board is not full
                return false;
            }
        }
    }
    return true;
}

int makeMove(const char board[][26], int n, char turn, int *row, int *col){
    // set to -1 for error checking
    int bestScore = -1;
    bool bestMoveFound = false;
    // using for loop in this manner means lowest row takes priority then lowest col
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (board[i][j] == EMPTY && isMoveLegal(board, n, i, j, turn)) {
                int score = totalPiecesFlips(board, n, i, j, turn);
                if (score > bestScore || (!bestMoveFound)) {
                    bestScore = score;
                    // using pointers to change value of row and col move in main
                    *row = i;
                    *col = j;
                    bestMoveFound = true;
                }
            }
        }
    }
    
    if (!bestMoveFound) {
        *row = -1;
        *col = -1;
        return 0;
    }
    return bestScore;
}
/*
int main(void) {
    int dimensions = 0;
    char board[ROWS][COLS];
    char moveInput[3];
    char compColor = '\0';
    char humColor = '\0';

    boardDimensions(&dimensions);
    initializeBoard(board, dimensions);

    printf("Computer plays (B/W) : ");
    scanf(" %c", &compColor);

    setOtherPlayerColor(compColor, &humColor);
    char currColor = BLACK;
    printBoard(board, dimensions);

    while (1) {
        // checks board for legal moves
        
        if (legalMoveLeft(board, dimensions, currColor)) {
            if (currColor == compColor) {
                // set to -1 for error checking
                int compRow = -1, compCol = -1;
                // checks for move with most flips
                bestComputerMove(board, dimensions, compColor, &compRow, &compCol);
                // sets best piece to colour
                board[compRow][compCol] = compColor;
                for (int i = -1; i <= 1; i++) {
                    for (int j = -1; j <= 1; j++) {
                        if (i == 0 && j == 0){
                            continue;
                        }
                        // checks for legal flip if possible
                        if (checkLegalInDirection(board, dimensions, compRow, compCol, compColor, i, j)){
                            flipDirection(board, dimensions, compRow, compCol, compColor, i, j);
                        }
                    }
                }
                printf("Computer places %c at %c%c.\n", compColor, compRow + 'a', compCol + 'a');
                printBoard(board, dimensions);
            } else {
                // human turn
                printf("Enter move for colour %c (RowCol): ", currColor);
                scanf("%2s", moveInput);

                int humRow = moveInput[0] - 'a';
                int humCol = moveInput[1] - 'a';
                // if human makes invalid move, computer wins immediately
                if (!positionInBounds(dimensions, humRow, humCol) || board[humRow][humCol] != EMPTY || !isMoveLegal(board, dimensions, humRow, humCol, currColor)) {
                    printf("Invalid move.\n");
                    printf("%c player wins.\n", compColor);
                    return 0;
                }

                // human move
                board[humRow][humCol] = humColor;
                for (int i = -1; i <= 1; i++) {
                    for (int j = -1; j <= 1; j++) {
                        if (i == 0 && j == 0){
                            continue;
                        }
                        // checks for legal flip if possible
                        if (checkLegalInDirection(board, dimensions, humRow, humCol, humColor, i, j)){
                            flipDirection(board, dimensions, humRow, humCol, humColor, i, j);
                        }
                    }
                }
                printBoard(board, dimensions);
            }

        } else {
            printf("%c player has no valid move.\n", currColor);
        }
        
        
        // checks if board is full or if neither players have a move left, if true then breaks out of game loop
        if (boardIsFull(board, dimensions) || (!legalMoveLeft(board, dimensions, BLACK) && !legalMoveLeft(board, dimensions, WHITE))) {
            break;
        }
        
        // switch colors
        setOtherPlayerColor(currColor, &currColor);
    }
    
    // count pieces and announce result
    int numBlackPieces = 0;
    int numWhitePieces = 0;
    countPieces(board, dimensions, &numBlackPieces, &numWhitePieces);
    if (numBlackPieces > numWhitePieces) {
        printf("B player wins.\n");
    } else if (numWhitePieces > numBlackPieces) {
        printf("W player wins.\n");
    } else {
        printf("Draw!\n");
    }
    
    return 0;
}
*/