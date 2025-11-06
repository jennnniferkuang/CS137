#include <stdio.h>
#include "functions.h"

void square(int w){
    int n = 1;
    for (int i = 0; i < w; i++){
        for (int j = 0; j < w; j++){
            printf("%d ", n);
            n++;
        }
        printf("\n");
    }
} // end square

void spiral(int w){
    int currW = w, n = 1;

    for (; n <= currW; n++)
        printf("%d ", n);
    
    n -= 1;

    while(currW > 0){
        currW--;
        for(int i = 0; i < currW; i++){
            n += w;
            printf("%d ", n);
        }
        for(int i = 0; i < currW; i++){
            n -= 1;
            printf("%d ", n);
        }

        currW--;

        for(int i = 0; i < currW; i++){
            n -= w;
            printf("%d ", n);
        }
        for(int i = 0; i < currW; i++){
            n += 1;
            printf("%d ", n);
        }
    }
} // end spiral

void rotation(int w){
    int currW = w - 1;
    int a, b, c, d = 0;

    while(currW > 0){
        a = d + 1;
        b = a + currW;
        c = b + (w * currW);
        d = c - currW;

        
        for (int i = 0; i < currW; i++){
            printf("%d ", a);
            a++;
            printf("%d ", b);
            b += w;
            printf("%d ", c);
            c--;
            printf("%d ", d);
            d -= w;
        }

        d += w;        
        currW -= 2;
    }

    if (w % 2 == 1){
        a = d + 1;
        printf("%d", a);
    }
} // end rotation