#include <stdio.h>

void numberPairs(int n){
    // base case
    if (n == 0)
        return;
    // recursive case
    numberPairs(n/10);
    int nextDig = (n%100)/10;
    if (n%10 != nextDig)
        printf("%d%d", n%10, n%10);
}