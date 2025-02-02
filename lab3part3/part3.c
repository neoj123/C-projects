#include <stdio.h>

int main(void) {

    // Variable Declaration
    int dollar_amount;
    int number_of_bills;
    int counter = 0;

    // Input
    while (1) {

        if (counter < 1) {
            printf("Please enter an amount in dollars ($): ");
            scanf("%d", &dollar_amount);
        
            if (dollar_amount % 5 == 0) {
                break;
            } else {
                counter++;
            }
        }
        if (counter > 0){
            printf("The amount should be a multiple of $5. ");
            scanf("%d", &dollar_amount);
        
            if (dollar_amount % 5 == 0) {
                break;
            } else {
                counter++;
            }

        }

    }

    // Processing and Output
    number_of_bills = dollar_amount /100;
    if (number_of_bills > 0) {
        printf("$100: %d\n", number_of_bills);
        dollar_amount -= number_of_bills*100;
    }

    number_of_bills = dollar_amount /50;
    if (number_of_bills > 0) {
        printf("$50: %d\n", number_of_bills);
        dollar_amount -= number_of_bills*100;
    }

    number_of_bills = dollar_amount /20;
    if (number_of_bills > 0) {
        printf("$20: %d\n", number_of_bills);
        dollar_amount -= number_of_bills*100;
    }

    number_of_bills = dollar_amount /10;
    if (number_of_bills > 0) {
        printf("$10: %d\n", number_of_bills);
        dollar_amount -= number_of_bills*100;
    }

    number_of_bills = dollar_amount /5;
    if (number_of_bills > 0) {
        printf("$5: %d\n", number_of_bills);
        dollar_amount -= number_of_bills*100;
    }

    return 0;

}
