#include <stdio.h>
#include <string.h>  

int main() {

    // Variable Declaration
    const double COULOUMBS_CONST = 8.9875 * (1e9);
    double q1 = 0;
    char suffix1, suffix2, suffix3, suffix4;
    double q2 = 0;
    double distance = 0;
    double force = 0;

    // Input
    printf("Enter the value of the two charges separated by a space: ");
    scanf("%lf%cC  %lf%cC", &q1, &suffix1, &q2, &suffix2);
    printf("Enter distance between charges in metres: ");
    scanf("%lf", &distance);

    // Processing
    if (suffix1 == 'n') { 
        q1 *= 1e-9;
    } else {
        q1 *= 1e-6;
    }

    if (suffix2 == 'n') {
        q2 *= 1e-9;
    } else {
        q2 *= 1e-6;
    }

    force = COULOUMBS_CONST * q1 * q2 / (distance*distance);
    
    if (force < 0){
        force *= -1;
    }

    // output
    if (force < 1 && force >= 1e-3){
        suffix3 = 'm';
        force *= 1e3;
        printf("The force between charges is %.2lf%cN (less than 1N)\n", force, suffix3);
    } else if (force < 1e-3 && force >= 1e-6){
        suffix3 = 'u';
        suffix4 = 'm';
        force *= 1e6;
        printf("The force between charges is %.2lf%cN (less than 1%cN)\n", force, suffix3, suffix4);
    } else if (force < 1e-6 && force >= 1e-9) {
        suffix3 = 'n';
        suffix4 = 'u';
        force *= 1e9;
        printf("The force between charges is %.2lf%cN (less than 1%cN)\n", force, suffix3, suffix4);
    } else {

        printf("The force between charges is %.2lfN (1N or greater)\n", force);

    }

    return 0;
}