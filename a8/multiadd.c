#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

// You must also assume that all values in the array are less or equal to n (This is an important hint).
//  The Function returns the result of applying multi-add operation on the values in the array a.

// long long int multiadd(long long int a[], int n){
//     // put all a into a new array where each element is count of occurrences in a
//     // probably use pointer for dynamic size later on (calloc)
//     // then technically new array is sorted
//     // just iterate through new array

//     long long int* newA = malloc(n*sizeof(long long int));
//     for (int i = 0; i < n; i++)
//         newA[i] = 0;

//     for (int i = 0; i < n; i++)
//         newA[a[i]]++;

//     long long int* newNewA = malloc((n/2)*sizeof(long long int));
//     int j = 0;
//     for (int i = 0; i < n; i++){
        
//     }
// }


long long int* countingSort(long long int arr[], int n) {
    int *count = calloc(n + 1, sizeof(int)); 
    for (int i = 0; i < n; i++) {
        count[arr[i]]++;
    }

    long long int *sorted = malloc(n * sizeof(long long int));
    int index = 0;
    // O(2n) = O(n)
    /* Since the TOTAL iterations of the inner while loop = n, so it runs n 
     * times in for and n times in while but not n times for each i in the for
     */
    for (int i = 0; i <= n; i++) {
        while (count[i] > 0) {
            sorted[index++] = i;
            count[i]--;
        }
    }

    free(count);
    return sorted;
}

long long int multiadd(long long int a[], int n) {

    long long int *curr = countingSort(a, n);

    int multiStep = 1;
    
    // O(2n) = O(n)
    /* Total inner for loop runs for n+ n/2 + n/4 + n/8 + ... times, so sum->2n
     * No matter how many times the while loop runs, it will only be the sum of
     * the inner for loop iterations, will never exceed 2n
     */
    while (n > 1) {
        long long int *next = malloc((n / 2) * sizeof(long long int));

        for (int i = 0; i < n / 2; i++) {
            if (multiStep) {
                next[i] = curr[2*i] * curr[2*i + 1];
            } else {
                next[i] = curr[2*i] + curr[2*i + 1];
            }
        }

        free(curr);
        curr = next;
        n /= 2;
        multiStep = !multiStep;
    }

    long long int result = curr[0];
    free(curr);
    return result;
}


int main(void){
    long long int a[8] = {1,4,3,6,5,3,2,8};
    assert(748 == multiadd(a,8));
    long long int b[16] = {0};
    assert(0 == multiadd(b,16));
    long long int c[16] = {1,6,5,8,6,7,5,4,8,9,10,2,12,14,1,1};
    assert(27498 == multiadd(c,16));
    
    return 0;
}