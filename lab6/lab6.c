#include <stdio.h>
#include <stdbool.h>

#define ROWS 6
#define COLS 6
#define EMPTY '-'
#define RED 'R'
#define YELLOW 'Y'

void initializeBoard(char gameBoard[ROWS][COLS]){
    for (int i = 0; i<ROWS; i++){
        for(int j = 0; j<COLS; j++){
            gameBoard[i][j] = EMPTY;
        }
    }
}

void printBoard(char gameBoard[ROWS][COLS]){
    for (int i = ROWS-1; i>=0; i--){

        for (int j = 0; j<COLS;j++){
            if (gameBoard[i][j] == RED){
                printf("%c",RED);
            } else if(gameBoard[i][j] == YELLOW){
                printf("%c",YELLOW);
            } else{
                printf("%c",gameBoard[i][j]);   
            }
        }
        printf("\n");
    }
}

int getInput(char gameBoard[ROWS][COLS], char turn){
    
    int column = 0;
    int full = 0;
    if(turn == RED){
        do{
            full = 0;
            printf("Red, please enter a valid column number (0-5): ");
            scanf("%d",&column);
            for (int i = 0; i< ROWS; i++){
                if (gameBoard[i][column] != EMPTY){
                    // if all pieces in column aren't empty then full will equal 6, making the column invalid
                    full++;
                }
            }
        } while(column>5 || column <0 || full == 6);
        
    } else {
        do{
            full = 0;
            printf("Yellow, please enter a valid column number (0-5): ");
            scanf("%d",&column);
            for (int i = 0; i< ROWS; i++){
                if (gameBoard[i][column] != EMPTY){
                    // if all pieces in column aren't empty then full will equal 6, making the column invalid
                    full++;
                }
            }
        } while(column>5 || column <0 || full == 6);
    }

    return column;
    
}

void insertPiece(char gameBoard[ROWS][COLS], int columnEntered, char turn){
    // goes through column by checking every one of its rows
    if(turn == RED){
        for (int i = 0; i< ROWS; i++){
            // sets spot to RED if empty
            if (gameBoard[i][columnEntered] == EMPTY){
                gameBoard[i][columnEntered] = RED;
                break;
            }
        }
    } else {
        for (int i = 0; i< ROWS; i++){
            // sets spot to YELLOW if empty
            if (gameBoard[i][columnEntered] == EMPTY){
                gameBoard[i][columnEntered] = YELLOW;
                break;
            }
        }
    }

}

void switchTurn(char* turn){
    // swaps value of turn using it's memory address
    if (*turn == RED){
        *turn = YELLOW;
    } else {
        *turn = RED;
    }
}

bool checkOneDirection(char gameBoard[ROWS][COLS], int row, int col, int rowDir, int colDir){

    // assumes true until proven false
    bool fourInARow = true;
    char piece = gameBoard[row][col];
    if (piece == EMPTY){
        fourInARow= false;
    }

    for (int i = 1; i < 4; i++){
        // going to next piece in specified row and col direction
        int nextRowPiece = row + rowDir * i;
        int nextColPiece = col + colDir * i;
        // false if next piece isn't in board
        if (nextRowPiece < 0 || nextRowPiece >= ROWS || nextColPiece < 0 || nextColPiece >= COLS){
            fourInARow = false;
        }
        // false if next piece isn't the same colour
        if (gameBoard[nextRowPiece][nextColPiece] != piece){
            fourInARow = false;
        }
    }

    return fourInARow;

}

bool checkWinner(char gameBoard[ROWS][COLS]){
    // check all pieces
    bool win = false;
    for (int i = 0; i < ROWS; i++){
        for (int j = 0; j < COLS; j++){
            if (gameBoard[i][j] == EMPTY){
                // runs next iteration of for loop
                continue;
            }
            // 4 in a row to the right
            if (checkOneDirection(gameBoard, i, j, 0, 1)){
                win = true;
            }
            // 4 in a row up
            if (checkOneDirection(gameBoard, i, j, 1, 0)){
                win = true;
            }
            // 4 in a row diag up right
            if (checkOneDirection(gameBoard, i, j, 1, 1)){
                win = true;
            }
            // 4 in a row diag up left
            if (checkOneDirection(gameBoard, i, j, 1, -1)){
                win = true;
            }
        }
    }
    return win;
}

bool boardIsFull(char gameBoard[ROWS][COLS]) {
    // board is full if top row is full
    for (int j = 0; j < COLS; j++){
        if (gameBoard[ROWS-1][j] == EMPTY)
            return false;
    }
    return true;
}
    
int main(void) {

    // VARIABLE DECLARATION
    char gameBoard[ROWS][COLS];
    initializeBoard(gameBoard);
    char turn = RED;
    int enteredColumn = 0;
    bool winner = false;
    bool tie = false;

    // both need to be false for loop to run
    while (!winner && !tie) {
        printBoard(gameBoard);
        enteredColumn = getInput(gameBoard, turn);
        insertPiece(gameBoard, enteredColumn, turn);
        
        if (checkWinner(gameBoard)) {
            winner = true;
        } else if (boardIsFull(gameBoard)) {
            tie = true;
        } else {
            // need memory address of turn to be able to switch it in function
            switchTurn(&turn);
        }
    }

    // red win
    if (winner && (turn == RED)) {
        printf("Red wins!\n");
        printf("Final board: \n");
        printBoard(gameBoard);
    // yellow win
    } else if (winner && (turn == YELLOW)) {
        printf("Yellow wins!\n");
        printf("Final board: \n");
        printBoard(gameBoard);
    // tie
    } else if (tie){
        printf("It's a tie\n");
        printf("Final board: \n");
        printBoard(gameBoard);  
    }
    
    return 0;

}