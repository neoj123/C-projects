#include <stdio.h>
#include <stdlib.h>

int main(void) {

    // Variable Declaration
    int num;
    int counter =0;
    int lucky_counter =0;
    int temp;

    // Input
    printf("Input an integer: ");
    scanf("%d", &num);

    // Processing
    while(num != 0){
        temp = abs(num);
        temp %= 10;
        if (temp == 7) {
            counter++;
        }
        num /= 10;
    }
    
    if (counter == 3) {
        lucky_counter++;
    }

    // Second processing
    while (1){

        counter = 0;

        printf("Input an integer (0 to stop): ");
        scanf("%d", &num);
        if (num == 0){
            break;
        }

        while(num != 0){
            temp = abs(num);
            temp %= 10;
            if (temp == 7) {
                counter++;
            }
            num /= 10;
        }

        if (counter == 3) {
            lucky_counter++;
        }
    }


    // Output
    printf("You entered %d lucky number(s)!\n", lucky_counter);
    return 0;

}
