#include <stdio.h>

int main(void) {

    // Variable Declaration
    double lengthCentimeters = 0;
    double lengthInches = 0;
    int numFeet = 0;
    int numInches = 0;

    // Input
    printf("Enter the length in centimeters (cm)\n");
    scanf("%lf", &lengthCentimeters);

    // Processing
    lengthInches = lengthCentimeters/2.54;
    numFeet = lengthInches/12;
    numInches = (int)lengthInches%12;

    // Output
    printf("The length is %dft %din\n", numFeet, numInches);
    
    return 0;

}
