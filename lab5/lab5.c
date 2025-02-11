#include <stdio.h>

#define ARRAY_SIZE 21

void printArray(int array[]){

    // prints all elements of array, " " if 0 and "*" if 1
    for (int i =0; i< ARRAY_SIZE; i++) {

        if (array[i] == 0) {
            printf(" ");
        } else {
            printf("*");
        }

    }

    printf("\n");
}

void initializeArray(int alive_index, int array[]){

    // sets all elements to 0
    for (int i =0; i< ARRAY_SIZE; i++) {
        array[i] = 0;
    }

    // sets element at aliveIndex to 1
    array[alive_index] = 1;

}

int getRuleOutcome(int rule, int left, int center, int right){

    // converts LCR to decimal value
    int decimal = left * 4 + center * 2 + right;

    // converts the rule to binary
    int bin[8] = {0};
    for (int i = 0; i <= 7; i++) {
        bin[i] = rule % 2;
        rule /= 2;
    }

    // returns the new value of center given rule and LCR
    return bin[decimal];
}

void calculateNextState(int current_array[], int next_array[], int rule){

    // Variable Declaration
    int left = 0;
    int center = 0;
    int right = 0;

    for (int i = 0; i < ARRAY_SIZE; i++){

        // cyclic
        if (i == 0) {
            left = current_array[20];
            center = current_array[i];
            right = current_array[i+1];
        } else if (i == 20){
            left = current_array[i-1];
            center = current_array[i];
            right = current_array[0];
        } else {
            left = current_array[i-1];
            center = current_array[i];
            right = current_array[i+1];
        }

        // sets center value of the next array to new value
        next_array[i] = getRuleOutcome(rule, left, center, right);

    }

}

void simulateGenerations(int iterations, int current_array[], int rule){

    // prints first array with live index
    printArray(current_array);

    // placeholder array
    int next_array[ARRAY_SIZE];
    
    for (int i = 1; i< iterations; i++){

        // prints new generation array
        calculateNextState(current_array, next_array, rule);
        printArray(next_array);

        // new generation array becomes old generation
        for (int j = 0; j< ARRAY_SIZE; j++){

            current_array[j] = next_array[j];

        }

    }


}

int main(void) {

    // Variable Declaration
    int alive_index;
    int rule;
    int iterations;
    int array[ARRAY_SIZE];

    // User Input
    printf("Enter input: ");
    scanf("%d %d %d", &alive_index, &rule, &iterations);

    // Initialize live index of array
    initializeArray(alive_index, array);

    // Run simulation of generations and print
    simulateGenerations(iterations, array, rule);

    return 0;

}