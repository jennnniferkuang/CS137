#include <stdio.h>
#include <stdbool.h>

int power(int b, int e){
    // base case
    if (e == 0)
        return 1;
    // recursive case
    return b * power(b, e-1);
} // end power

int calcDigs(int n){
    // base case
    if (n == 0)
        return 0;
    // recursive case
    return 1 + calcDigs(n/10);
} // end calcDigs

int narcissistHelper(int n, int digs){
    // base case
    if (n == 0)
        return 0;
    // recursive case
    return power(n % 10, digs) + narcissistHelper(n/10, digs);
} // end narcissistHelper

bool narcissist(int n){
    int digs = calcDigs(n);
    return n == narcissistHelper(n, digs);
} // end narcissist wrapper