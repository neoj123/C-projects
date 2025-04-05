#include <stdio.h>
#include <stdbool.h>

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

void boardConfig(char board[][COLS]) {
    char turn = '\0';
    char rowChar = '\0';
    char colChar = '\0';
    printf("Enter board configuration:\n");

    do {
        
        scanf(" %c%c%c", &turn, &rowChar, &colChar);
        // sloppy-ish code to break out of do while loop, because while condition is always true
        if (turn == '!' && rowChar == '!' && colChar == '!'){
            break;
        }
        int row = rowChar - 'a';
        int col = colChar - 'a';
        if (positionInBounds(ROWS, row, col)) {
            board[row][col] = turn;
        }
    } while (1);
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

void listAvailableMoves(char board[][COLS], int n, char color) {
    // assuming moves are available, if not, will not print anything
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){

            // checks for availability of the squares of every square
            if (board[i][j] == EMPTY && isMoveLegal(board, n, i, j, color)) {

                printf("%c%c\n", i + 'a', j + 'a');
                
            }
        }
    }
}

void flipDirection(char board[][COLS], int n, int row, int col, char color, int deltaRow, int deltaCol) {
    int rowCheck = row + deltaRow;
    int colCheck = col + deltaCol;

    // continues checking pieces while it's the opponents colour and in bounds
    while (board[rowCheck][colCheck] != color && positionInBounds(n, rowCheck, colCheck)) {
        board[rowCheck][colCheck] = color;
        rowCheck += deltaRow;
        colCheck += deltaCol;
    }
}

int main(void) {
    int dimensions = 0;
    char board[ROWS][COLS];
    char moveInput[4];

    boardDimensions(&dimensions);
    initializeBoard(board, dimensions);
    printBoard(board, dimensions);
    boardConfig(board);
    printBoard(board, dimensions);
    
    printf("Available moves for W:\n");
    listAvailableMoves(board, dimensions, WHITE);
    printf("Available moves for B:\n");
    listAvailableMoves(board, dimensions, BLACK);
    
    printf("Enter a move:\n");
    scanf("%3s", moveInput);
    
    // converting letter into int value 
    char moveColor = moveInput[0];
    int moveRow = moveInput[1] - 'a';
    int moveCol = moveInput[2] - 'a';
    
    if (!positionInBounds(dimensions, moveRow, moveCol) || board[moveRow][moveCol] != EMPTY || !isMoveLegal(board, dimensions, moveRow, moveCol, moveColor)) {
        printf("Invalid move.\n");
    } else {
        // sets piece to colour
        board[moveRow][moveCol] = moveColor;
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0){
                    continue;
                }
                // checks for legal flip if possible
                if (checkLegalInDirection(board, dimensions, moveRow, moveCol, moveColor, i, j)){
                    flipDirection(board, dimensions, moveRow, moveCol, moveColor, i, j);
                }

            }
        }
        printf("Valid move.\n");
    }
    
    printBoard(board, dimensions);
    return 0;

}