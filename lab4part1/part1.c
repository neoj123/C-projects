#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

bool inBounds(double x, double y) {
    return (x * x + y * y) <= 1.0;
}

double randDouble() {
    return (double)rand() / ((double)RAND_MAX);
}

int main(void) {

    // Variable Declaration
    int num_iterations;
    int counter = 0;
    double x;
    double y;
    double estimate_val;

    // Input
    printf("Number of monte carlo iterations: ");
    scanf("%d", &num_iterations);

    // Processing
    srand(42);
    for (int i = 0; i<num_iterations; i++) {

        x = randDouble();
        y = randDouble();

        if (inBounds(x, y)) {
            counter++;
        }
    }

    estimate_val = 4 * ((double)counter/num_iterations);

    // Output
   
    printf("Pi: %.4lf\n", estimate_val);
   
    return 0;

}
