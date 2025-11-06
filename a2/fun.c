#include <stdio.h>
#include "fun.h"

int isPrime(int n){
    if (n < 2)
        return 0;

    for (int factor = 2; factor < n; factor++){
        if (n % factor == 0)
            return 0;
    }

    return 1;
} // end isPrime helper

int isSophieGermainPrime(int p){
    if (isPrime(p) == 0)
        return 0;
    
    return isPrime(2*p + 1);
} // end isSophieGermainPrime

int power(int b, int e){
    int r = 1;
    for (int i = 0; i < e; i++)
        r *= b;
    return r;
} // end power helper

int base2nat(int bs, int num){
    int bs10num = 0, currDig, placeVal = 0; 
    while (num > 0){
        currDig = num % 10;
        num /= 10;
        bs10num += currDig * power(bs, placeVal);
        placeVal++;
    }
    return bs10num;
} // end base2nat

int nat2base(int bs, int num){
    int bsNum = 0, highestPlaceVal = 0, highestDig;
    
    while(power(bs, highestPlaceVal) <= num){
        highestPlaceVal++;
    }
    highestPlaceVal--;

    for (int i = highestPlaceVal; i >= 0; i--){
        int currBase = power(bs, i);
        highestDig = bs - 1;
        
        while (highestDig > 0 && currBase <= num){
            num -= currBase;
            bsNum++;
            highestDig--;
        }
        bsNum *= 10;
    }
    bsNum /= 10;
    return bsNum;
} // end nat2base