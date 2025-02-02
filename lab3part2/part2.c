#include <stdio.h>
#include <math.h>

int main(void) {

    // Variable Declaration
    double horiz_dist;
    double targ_height;
    double x_speed;
    double y_speed;
    const double ball_speed = 20.0;
    const double robot_height = 2.0;
    const double gravity = 9.81;

    // Input
    while(1){
        printf("Please enter the horizontal distance from the wall between 3 and 30 m: \n");
        scanf("%lf", &horiz_dist);
        if (horiz_dist>=3 && horiz_dist<=30){
            break;
        } 
    }

    while(1){
        printf("Please enter the target height between 3 and 6 m: \n");
        scanf("%lf", &targ_height);
        if (targ_height>=3 && targ_height<=6){
            break;
        }
    }

    // Processing
    for (double i = 1; i<=89; i++) {
        
        double radians = i*M_PI/180.0;
        x_speed = ball_speed*cos(radians);
        y_speed = ball_speed*sin(radians);

        double time_travel = horiz_dist/x_speed;
        double y = robot_height + y_speed*time_travel - 0.5*gravity*(time_travel*time_travel);

        if (fabs(y-targ_height) <= 0.3){
                // Output
                printf("The angle should be %.2lf\n", i);
                break;
        }

    }

    return 0;

}
