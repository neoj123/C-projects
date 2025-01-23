#include <stdio.h>

int main() {

    // Variable Declaration
    int encrypt_combo = 0;
    int real_combo = 0;
    int tens = 0;
    int hunds = 0;
    int counter = 0;

    // Input
    printf("Enter an encrypted 4-digit combination: ");
    scanf("%d", &encrypt_combo);
 
    // Processing
    while (counter < 4){
        // for tens digit
        if (counter == 1){
            real_combo *= 10;
            tens = 10*(9 - (encrypt_combo % 10));
        // for hundreds digit
        } else if (counter == 2) {
            real_combo *= 10;
            hunds = 100*(9 - (encrypt_combo % 10));
        } else {
            real_combo = real_combo *10 + (encrypt_combo % 10);
        }
        encrypt_combo /= 10;
        counter++;
    }

    // adding stored tens and hundreds digits
    real_combo = real_combo + tens + hunds;

    // Output
    // accounts for cases where real_code has a 0 in front
    if (real_combo > 999){
        printf("\nThe real combination is: %d\n", real_combo);
    } else if (real_combo > 99 && real_combo < 1000) {
        printf("\nThe real combination is: 0%d\n", real_combo);
    } else if (real_combo > 9 && real_combo < 100) {
        printf("\nThe real combination is: 00%d\n", real_combo);
    } else {
        printf("\nThe real combination is: 000%d\n", real_combo);
    }

    return 0;
}