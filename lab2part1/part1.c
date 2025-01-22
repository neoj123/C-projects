#include <stdio.h>
#include <math.h>

int main(void) {

    // Variable Declaration
    const double GRAV_CONSTANT = 6.6726 * (1e-11);
    double circ = 0;
    double accel = 0;
    double radius = 0;
    double mass = 0;
    double escape_velocity = 0;

    // Input
    printf("Circumference (km) of planet:\n");
    scanf("%lf", &circ);
    printf("Acceleration due to gravity (m/s^2) on planet:\n");
    scanf("%lf", &accel);
 
    // Processing
    radius = (circ/2)/M_PI;
    mass = (accel*(radius*radius*1e6)/GRAV_CONSTANT);
    escape_velocity = sqrt(2*GRAV_CONSTANT*mass/(radius*1000));
    // Unit Conversion
    mass = mass/(1e21);
    escape_velocity = escape_velocity/1000;

    // Output
    printf("\nCalculating the escape velocity...\n");
    printf("Planet radius: %.1lf km\n", radius);
    printf("Planet mass: %.1lf x 10^21 kg\n", mass);
    printf("Escape velocity: %.1lf km/s\n", escape_velocity);
    
    return 0;

}
