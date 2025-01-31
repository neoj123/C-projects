#include <stdio.h>

int main(void) {
  int iterations;
  printf("Enter the number of iterations: ");
  scanf("%d", &iterations);

  double estimate = 0.0;
  for (int i = 0; i < iterations; ++i) {
    double denominator = i * 2 + 1;
    double term = 1.0 / denominator;
    if (i % 2 == 0) {
      estimate += term;
    }
    else {
      estimate -= term;
    }
  }
  estimate *= 4.0;

  printf("Estimate of Pi: %lf\n", estimate);
  return 0;
}
