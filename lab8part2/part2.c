#include <stdio.h>
#include <stdbool.h>
#include "lab8part2.h"
#include <sys/time.h>
#include <sys/resource.h>

#define ROWS 26
#define COLS 26
#define EMPTY 'U'
#define BLACK 'B'
#define WHITE 'W'
#define TIMEOUT -10000000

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

static bool gameOver(char board[][26], int n) {
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (board[i][j] == EMPTY) {
                if (isMoveLegal(board, n, i, j, BLACK) || isMoveLegal(board, n, i, j, WHITE))
                    return false;
            }
        }
    }
    return true;
}

void copyBoard(const char board[][26], char copyOfBoard[][26], int n) {
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            copyOfBoard[i][j] = board[i][j];
        }
    }
}

double getCurrentTime() {
    // gets current CPU user time
    struct rusage usage;
    struct timeval t;
    getrusage(RUSAGE_SELF, &usage);
    t = usage.ru_utime;
    return t.tv_sec + t.tv_usec / 1000000.0;
}

static int evaluateBoard(const char board[][26], int n, char maxPlayer) {
    // evaluates board from the perspective of the "maxPlayer"
    int counterMax = 0;
    int counterOpp = 0;
    char opponent = '\0';
    if (maxPlayer == WHITE){
        opponent = BLACK;
    } else {
        opponent = WHITE;
    }
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (board[i][j] == maxPlayer)
                counterMax++;
            else if (board[i][j] == opponent)
                counterOpp++;
        }
    }
    return counterMax - counterOpp;
}

static void applyMove(char board[][26], int n, int row, int col, char color) {
    // flips the pieces, exact move code as before but put into a function
    board[row][col] = color;
    for (int i = -1; i <= 1; i++){
        for (int j = -1; j <= 1; j++){
            if (i == 0 && j == 0){
                continue;
            }
            if (checkLegalInDirection(board, n, row, col, color, i, j)){
                flipDirection(board, n, row, col, color, i, j);
            }
        }
    }
}

static int minimax(char board[][26], int n, char turn, int depth, int alpha, int beta, char maxPlayer, double startTime, double timeLimit) {
    double currentTime = getCurrentTime();
    // if time runs out return timeout flag
    if (currentTime - startTime >= timeLimit){
        return TIMEOUT;
    }
    // if depth is 0 or the game is over, return board eval state
    if (depth == 0 || gameOver(board, n)){
        return evaluateBoard(board, n, maxPlayer);
    }
    // if current player has no moves, pass to opponent
    if (!legalMoveLeft(board, n, turn)) {
        char opponent = '\0';
        if(turn == WHITE){
            opponent = BLACK;
        }else{
            opponent = WHITE;
        }
        return minimax(board, n, opponent, depth, alpha, beta, maxPlayer, startTime, timeLimit);
    }
    char opponent = '\0';
    if(turn == WHITE){
        opponent = BLACK;
    } else{
        opponent = WHITE;
    }

    // maximizing, maxPlayer's turn
    if (turn == maxPlayer) {
        int maxEval = -1000000;
        for (int i = 0; i < n; i++){
            for (int j = 0; j < n; j++){
                // for every legal move
                if (board[i][j] == EMPTY && isMoveLegal(board, n, i, j, turn)) {
                    char temp[26][26];
                    copyBoard(board, temp, n);
                    applyMove(temp, n, i, j, turn);
                    int eval = minimax(temp, n, opponent, depth - 1, alpha, beta, maxPlayer, startTime, timeLimit);
                    // if time runs out, return timeout flag
                    if (eval == TIMEOUT){
                        return TIMEOUT;
                    }
                    if (eval > maxEval){
                        maxEval = eval;
                    }
                    if (maxEval > alpha){
                        alpha = maxEval;
                    }
                    if (beta <= alpha){
                        return maxEval;
                    }
                }
            }
        }
        return maxEval;
    // maximizing, not maxPlayer's turn
    } else {
        int minEval = 1000000;
        for (int i = 0; i < n; i++){
            for (int j = 0; j < n; j++){
                if (board[i][j] == EMPTY && isMoveLegal(board, n, i, j, turn)) {
                    char temp[26][26];
                    copyBoard(board, temp, n);
                    applyMove(temp, n, i, j, turn);
                    int eval = minimax(temp, n, opponent, depth - 1, alpha, beta, maxPlayer, startTime, timeLimit);
                    if (eval == TIMEOUT){
                        return TIMEOUT;
                    }
                    if (eval < minEval){
                        minEval = eval;
                    }
                    if (minEval < beta){
                        beta = minEval;
                    }
                    if (beta <= alpha){
                        return minEval;
                    }
                }
            }
        }
        return minEval;
    }
}

int makeMove(const char board[][26], int n, char turn, int *row, int *col){
    double startTime = getCurrentTime();
    double timeLimit = 0.90;  // maximum time
    int bestScoreOverall = -1000000;
    int bestRowOverall = -1, bestColOverall = -1;
    int depth = 1;
    // uses copy for iteration
    char boardCopy[26][26];
    copyBoard(board, boardCopy, n);
    // increases depth of search until timeLimit
    while (getCurrentTime() - startTime < timeLimit) {
        int currentBestScore = -1000000;
        int currentBestRow = -1, currentBestCol = -1;
        // every legal move at depth
        for (int i = 0; i < n; i++){
            for (int j = 0; j < n; j++){
                if (boardCopy[i][j] == EMPTY && isMoveLegal(boardCopy, n, i, j, turn)) {
                    char temp[26][26];
                    copyBoard(boardCopy, temp, n);
                    applyMove(temp, n, i, j, turn);
                    // uses minimax with depth-1
                    char opponent = '\0';
                    if (turn == WHITE){
                        opponent = BLACK;
                    }
                    else{
                        opponent = WHITE;
                    }

                    int score = minimax(temp, n, opponent, depth - 1, -1000000, 1000000, turn, startTime, timeLimit);
                    if (score == TIMEOUT) {
                        break;
                    }
                    if (score > currentBestScore) {
                        currentBestScore = score;
                        currentBestRow = i;
                        currentBestCol = j;
                    }
                }
            }
        }
        // if move was found at this depth, it is new best move
        if (currentBestRow != -1) {
            bestScoreOverall = currentBestScore;
            bestRowOverall = currentBestRow;
            bestColOverall = currentBestCol;
        }

        // increasing depth for next search
        depth++;
    }

    if (bestRowOverall == -1) {
        *row = -1;
        *col = -1;
        return 0;
    }

    *row = bestRowOverall;
    *col = bestColOverall;
    return bestScoreOverall;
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