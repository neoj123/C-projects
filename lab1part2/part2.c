#include <stdio.h>

int main() {

    // Variable Declaration
    const double TAX_RATE = 1.13;
    double donutPrice = 0;
    int numDonuts = 0;
    int freeDonuts = 0;
    int paidDonuts = 0;
    double totalPrice = 0;

    // Input
    printf("Enter the price per donut in CAD\n");
    scanf("%lf", &donutPrice);

    printf("Enter the number of donuts\n");
    scanf("%d", &numDonuts);

    // Processing, every 4 donuts bought, there is 1 donut free of charge
    freeDonuts = numDonuts/4;
    paidDonuts = numDonuts-freeDonuts;
    totalPrice = (donutPrice*TAX_RATE) * paidDonuts;

    // Output
    printf("You are getting %d free donut(s)\n",freeDonuts);
    printf("You should pay $%.2lf\n", totalPrice);

    return 0;
}