#include <math.h>
#include <stdio.h>

int main(void) {
  double number;
  printf("Approximate the square root of: ");
  scanf("%lf", &number);

  const double PRECISION = 0.0001;
  double old_guess;
  double new_guess = 1.0;
  int iteration = 0;

  do {
    old_guess = new_guess;
    new_guess = (old_guess + (number / old_guess)) / 2;
    ++iteration;
    printf("Iteration %d: %lf\n", iteration, new_guess);
  } while (fabs(old_guess - new_guess) > PRECISION);

  return 0;
}
