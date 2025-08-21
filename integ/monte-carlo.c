#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define LIMIT 100



double monte_carlo(double (*f)(double), double a, double b, unsigned long long n) {
    double sum = 0.;
    for (unsigned long long i = 0; i < n; ++i) {
        double xi = (double) rand() / RAND_MAX * (b - a) + a;
        sum += f(xi);
    }
    return sum * (b - a) / n;
}

double f (double x) {
    return x * x + 2;
}

double f2 (double x){
    return 6 * sin(x);
}

int main() {
    srand(time(NULL));
    double res = monte_carlo(f2, 0.36326, 1.91172, 10000) -  monte_carlo(f, 0.36326, 1.91172, 10000);
    printf("res - %f", res);
}