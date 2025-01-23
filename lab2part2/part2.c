#include <stdio.h>

int main() {

    // Variable Declaration
    int encrypt_combo = 0;
    int real_combo = 0;
    int tens = 0;
    int hunds = 0;

    // Input
    printf("Enter an encrypted 4-digit combination: ");
    scanf("%d", &encrypt_combo);
 
    // Processing
    while (encrypt_combo){
        // for tens digit
        if (real_combo > 0 && real_combo < 10){
            real_combo = real_combo*10;
            tens = 10*(9 - (encrypt_combo % 10));
        // for hundreds digit
        } else if (real_combo >= 10 && real_combo < 100) {
            real_combo = real_combo*10;
            hunds = 100*(9 - (encrypt_combo % 10));
        } else {
            real_combo = real_combo *10 + (encrypt_combo % 10);
        }
        encrypt_combo /= 10;
    }

    // adding stored tens and hundreds digits
    real_combo = real_combo + tens + hunds;

    // Output
    printf("\nThe real combination is: %d\n", real_combo);
    return 0;
}