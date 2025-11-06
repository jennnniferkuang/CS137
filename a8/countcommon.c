#include <stdio.h>
#include <assert.h>

// You must not create any additional arrays. 
/*
int count_common(long long int a[], long long int n1, long long int b[], long long int n2){
    int aI = 0, bI = 0;
    int count = 0;

    while (aI < n1 || bI < n2){
        if (a[aI] == b[bI]){
            count++;
            while (aI < n1-1 && a[aI+1] == b[bI])
                aI++;
            while (bI < n2-1 && b[bI + 1] == a[aI])
                bI++;
        }
        
        aI++;
        bI++;
    }

    return count;
}*/

int count_common(long long int a[], long long int n1, long long int b[], long long int n2){
    int aI = 0, bI = 0;
    int count = 0;

    while (aI < n1 && bI < n2){
        if (a[aI] == b[bI]) {
            count++;

            long long int currA = a[aI];
            long long int currB = b[bI];
            while (aI < n1 && a[aI] == currA) aI++;
            while (bI < n2 && b[bI] == currB) bI++;
        } 

        else if (a[aI] < b[bI]) {
            long long int currA = a[aI];
            while (aI < n1 && a[aI] == currA) aI++;
        } 
        
        else {
            long long int currB = b[bI];
            while (bI < n2 && b[bI] == currB) bI++;
        }
    }

    return count;
}

/*
int main(void){
    long long int a1[4] = {1,1,1,1};
    long long int b1[8] = {1,1,1,1,1,1,1,1};
    assert(1 == count_common(a1,4,b1,8));
    long long int a2[8] = {1,3,3,4,5,8,9,100};
    long long int b2[7] = {4,4,8,15,20,40,100};
    assert(3 == count_common(a2,8,b2,7));
   
    return 0;
}
*/