#include <stdio.h>
#include <assert.h>

int main(void){
    int a[] = {10, 20 , 30, 40 , 50};
    int *pa = a;

    assert(a[3] == ___); // 40
    assert(sizeof(a) == ___); // 20 (5 elements * size of int (4))
    assert(sizeof(*a) == ___); // 4 (size of first element, int)
    assert(sizeof(pa) == ___); // 8 (size of pointer is ALWAYS 8)
    assert(*a== ___); // 10
    assert(*(pa+2) == ___); //
    assert(*(pa++) == ___); //
}

/* Tail recursion: 
 * Nothing after the "return" call, so no "return n + functionName(n);"
 */

// Convert to tail recursion
int fun1(int n){
    if (n>0) return n%10 + fun1(n/10);
    else return 0;
}

int fun2(int n){
    return fun2Helper(n, 0);
}

int fun2Helper(int n, int res){
    if (n==0) return res;
    return fun2Helper(n/10, res + n%10);
}