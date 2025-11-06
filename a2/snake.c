#include <stdio.h>

int main(void){

    int n;
    int tailIndex = 1, headIndex = 3;

    scanf("%d", &n);

    while (headIndex < n){
        for(int i = 0; i < n; i++){

            if (i > headIndex && i % 2 == 1) // before head and contains food
                printf(".");
            else if (i == headIndex) // head
                printf("H");
            else if (i >= tailIndex && i < headIndex) // snake body
                printf("X");
            else // even space or after tailIndex
                printf("_");
        } // end for loop
        
        printf("\n");
        headIndex++;
        if (headIndex % 2 == 0)
            tailIndex++;

    } // end while loop

} // end main