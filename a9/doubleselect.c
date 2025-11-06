// #include <stdio.h>
// #include <stdlib.h>

// //Do not change it.
// void printarr(int a[], int len){
//     for (int i=0; i<len-1; i++)
//        printf("%d ", a[i]);
//     printf("%d\n", a[len-1]);
// }

// void swap(int *a, int *b) {
//   int temp = *a;
//   *a = *b;
//   *b = temp;
// }

// void doubleselectionsort(int a[], int len){
//     for (int init = 0; init < len - 1; init+=2) {
//         int minInit, maxInit;
//         if (a[init] > a[init+1]){
//             minInit = init+1;
//             maxInit = init;
//         }
//         else{
//             minInit = init;
//             maxInit = init+1;
//         }
//         int minI = minInit;
//         int maxI = maxInit;
//         for (int i = init + 2; i < len-1; i++) {
//             if (a[i] < a[minI])
//                 minI = i;
//             if (a[i] > a[maxI])
//                 maxI = i;
//         }
//     swap(&a[minI], &a[minInit]);
//     swap(&a[maxI], &a[maxInit]);
//     }
// }

// int main(void) {
    
//     int a[7] = {4, 4, 4, 0, 0, -10, -10};
//     doubleselectionsort(a,7);
//     printarr(a, 7);
//     int a2[5] = {6, 11, 2, -4, -1};
//     doubleselectionsort(a2,5);
//     printarr(a2, 5);
//     int a3[10] = {1, 8, 5, 4, 6, 2, 5, 6, 2, 9};
//     doubleselectionsort(a3,10);
//     printarr(a3, 10);
    
//     return 0;
// }


#include <stdio.h>

// Do not change this function
void printarr(int a[], int len) {
    for (int i = 0; i < len - 1; i++)
        printf("%d ", a[i]);
    printf("%d\n", a[len - 1]);
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void doubleselectionsort(int a[], int len) {
    if (len == 1){
        printarr(a, len);
    }

    for (int init = 0; init < len / 2; init++) {
        int minI = init;
        int maxI = init;
        
        for (int i = init + 1; i < len - init; i++) {
            if (a[i] < a[minI])
                minI = i;
            if (a[i] > a[maxI])
                maxI = i;
        }

        swap(&a[minI], &a[init]);

        if (maxI == init)
            maxI = minI;

        swap(&a[maxI], &a[len - init - 1]);

        printarr(a, len);
    }
}

/*
int main(void) {
    int a[7] = {4, 4, 4, 0, 0, -10, -10};
    doubleselectionsort(a, 7);

    int a2[5] = {6, 11, 2, -4, -1};
    doubleselectionsort(a2, 5);

    int a3[10] = {1, 8, 5, 4, 6, 2, 5, 6, 2, 9};
    doubleselectionsort(a3, 10);

    int a4[8] = {1, 4, 3, 6, 5, 7, 2, 8};
    doubleselectionsort(a4, 8);

    int a5[1] = {1};
    doubleselectionsort(a5, 1);

    return 0;
}
*/