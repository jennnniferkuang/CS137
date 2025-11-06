#include <stdio.h>

// calculates width of trunk
int calcW(int n){
    int w;
    if (n % 2 == 0)
        w = n / 2;
    else
        w = (n + 1) / 2;
    
    if (w % 2 == 0)
        w++;
    
    return w;
} // end calcW

// prints space i times
void spaceRepeat(int i){
    if (i > 0){
        printf(" ");
        spaceRepeat(i-1);
    }
} // end spaceRepeat

// prints + i times
void plusRepeat(int i){
    if (i > 0){
        printf("+");
        plusRepeat(i-1);
    }
} // end plusRepeat

// prints a line on the tree
void printLine(int n, int n0, int w){
    printf(".");
    // print lines containing trunk of tree
    if (n == -1){
        int sideW = (2 * n0 - 1 - w)/2;
        spaceRepeat(sideW);
        if (w == 1)
            printf("|");
        else{
            printf("|");
            spaceRepeat(w - 2);
            printf("|");
        }
        spaceRepeat(sideW);
    }
    // print lines containing top part of tree
    else{
        spaceRepeat(n-1);
        if (n == n0)
            printf("*");
        else{
            int innerW = (2*n0) - (2*n) - 1;
            printf("+");
            spaceRepeat(innerW);
            printf("+");
        }
        spaceRepeat(n-1);
    }
    printf(".\n");
} // end printLine

// main recursive function
void treeHelper(int n, int n0, int w){
    // print top of tree before base case
    printLine(n, n0, w);
    // base case: base of triangle, n = 0
    if (n == 1){
        printf("*");
        plusRepeat((2*n0) - 1);
        printf("*\n");
    }
    else
        treeHelper(n - 1, n0, w);
    // print trunk after recursive case
    printLine(-1, n0, w);
} // end treeHelper

// wrapper function, provides necessary parameters to treeHelper
void tree(int n){
    int w = calcW(n);
    treeHelper(n, n, w);
} // end tree