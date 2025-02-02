#include <stdlib.h>
#include <stdio.h>

int main(void) {

    // Variable Declaration
    int temp_threshold;
    int temp_boiling;
    const int water_boiling = 100;
    const int mercury_boiling = 357;
    const int copper_boiling = 1187;
    const int silver_boiling = 2193;
    const int gold_boiling = 2660;

    // Input
    printf("Enter the threshold in Celsius: ");
    scanf("%d", &temp_threshold);
    printf("Enter the observed boiling point in Celsius: ");
    scanf("%d", &temp_boiling);

    // Output
    if(abs(temp_boiling-water_boiling)<temp_threshold){
        printf("The substance you tested is: Water\n");
    } else if (abs(temp_boiling-mercury_boiling)<temp_threshold) {
        printf("The substance you tested is: Mercury\n");
    } else if (abs(temp_boiling-copper_boiling)<temp_threshold) {
        printf("The substance you tested is: Copper\n");
    } else if (abs(temp_boiling-silver_boiling)<temp_threshold) {
        printf("The substance you tested is: Silver\n");
    } else if (abs(temp_boiling-gold_boiling)<temp_threshold) {
        printf("The substance you tested is: Gold\n");
    } else {
        printf("Substance unknown.\n");
    }

    return 0;

}
