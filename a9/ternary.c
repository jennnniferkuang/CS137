#include <stdio.h>
#include <assert.h>

int ternarylastsearch(int L[], int len, int target){
	int beginning = 0;
    int end = len - 1;
    int result = -1;

    while (beginning <= end){

        // printf("Before %d %d", beginning, end);

        int mid1 = beginning + (end - beginning) / 3;
		int mid2 = end - (end - beginning) / 3;

		printf("Examining indices %d and %d\n", mid1, mid2);
        if (L[mid2] == target){
            result = mid2;
            beginning = mid2 + 1;
        }
        else if (L[mid1] == target) {
        	result = mid1;
            beginning = mid1 + 1;
            end = mid2 - 1;
        }
        else if (L[mid1] < target && L[mid2] > target){
            beginning = mid1 + 1;
			end = mid2 - 1;
        } 
        else if (L[mid1] > target){
            end = mid1 - 1;
        }
		else if (L[mid2] < target){
			beginning = mid2 + 1;
		}
    }
    return result;  // Return the last occurrence index or -1 if not found
}


int main(void) {
    int a[10] = {1, 2, 3, 4, 5, 6, 6, 6, 9, 100};
    assert(7 == ternarylastsearch(a,10,6));
    printf("\n");
    int a2[10] = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};
    assert(-1 == ternarylastsearch(a2,10,100));
    printf("\n");
    assert(-1 == ternarylastsearch(a2,10,11));
    printf("\n");
    assert(0 == ternarylastsearch(a2,10,2));
    printf("\n");
    int a3[12] = {6,6,6,6,6,6,6,6,6,6,6,6};
    assert(11 == ternarylastsearch(a3,12,6));
    printf("\n");

    // My test cases
    int a4[10] = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};
    assert(-1 == ternarylastsearch(a4,10,17));
    printf("\n");

    int a5[10] = {};
    assert(-1 == ternarylastsearch(a5,0,0));
    printf("\n");

    printf("START\n");

    int a6[10] = {1, 2, 3, 4, 5, 6, 6, 6, 9, 100};
    assert(7 == ternarylastsearch(a6, 10, 6));
    printf("\n");

    int a7[10] = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};
    assert(-1 == ternarylastsearch(a7, 10, 100));
    printf("\n");

    assert(-1 == ternarylastsearch(a7, 10, 11));
    printf("\n");

    assert(0 == ternarylastsearch(a7, 10, 2));
    printf("\n");

    int a8[12] = {6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6};
    assert(11 == ternarylastsearch(a8, 12, 6));
    printf("\n");

    int a9[7] = {1, 2, 3, 4, 5, 5, 5};
    assert(6 == ternarylastsearch(a9, 7, 5));
    printf("\n");

    int a11[10] = {2, 2, 2, 3, 4, 5, 6, 7, 8, 9};
    assert(2 == ternarylastsearch(a11, 10, 2));
    printf("\n");

    int a12[12] = {1, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    assert(1 == ternarylastsearch(a12, 12, 1));
    printf("\n");
    
    int a13[8] = {1, 3, 5, 7, 9, 11, 13, 15};
    assert(2 == ternarylastsearch(a13, 8, 5));
    printf("\n");

    int a14[10] = {1, 2, 3, 4, 4, 4, 5, 6, 7, 8};
    assert(5 == ternarylastsearch(a14, 10, 4));
    printf("\n");

    int a16[15] = {0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};
    assert(1 == ternarylastsearch(a16, 15, 0));
    printf("\n");

    return 0;
}