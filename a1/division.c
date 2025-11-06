#include <stdio.h>

int main(void){
    signed int num, denom, result;
    scanf("%d %d", &num, &denom);

    if (num < 0 && denom > 0)
        result = -1*(num*-1 + denom - 1)/denom;
    
    else if (num > 0 && denom < 0)
        result = -1*(num + denom*-1 - 1)/(denom*-1);

    else
        result = (num + denom - 1)/denom;

    printf("%d\n", result);
    return 0;
}