#include <stdio.h>
#include <math.h>
#define PI acos(-1)
// #include <assert.h>

/*
double f1(double x){
    return (x * x);
}

double f2(double x){
    return cos(x);
}

double f3(double x){
    return sqrt(x);
}
*/

double trapezoidal(double (*f)(double), double a, double b, double epsilon, int n){
    double prevArea = 0, currArea = 0, width;
    do{
        // printf("%d %0.9f ", cnt, currArea - prevArea);
        width = (b-a)/((double)n);
        prevArea = currArea;
        currArea = 0;
        for (int i = 0; i < n; i++){
            double x1 = a + (width * i);
            double x2 = a + (width* (i+1));
            currArea += (f(x2) + f(x1))*(width)*(0.5);
        }
        n *= 2;
        // printf("%g %g %0.20f\n", prevArea2, prevArea1, currArea);
    } while(fabs(prevArea - currArea) > epsilon);
    return currArea;
} // end trapezoidal

/*
int main(void){
    assert(fabs(trapezoidal(f1, 5, 10, 0.00001, 2) - 291.667) <= 0.001);
    assert(fabs(trapezoidal(f3, 1, 4, 0.00001, 2) - 4.666) <= 0.001);
    assert(fabs(trapezoidal(f2, PI/2, 3, 0.00001, 5) - -0.858879) <= 0.000001);
    return 0;
}
*/