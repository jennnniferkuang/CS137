#include <stdio.h>

int main(void){
    float Q, A, M;
    int F, standard, weighted;
    scanf("%f %f %f", &Q, &A, &M);

    standard = (50.0 - 0.05*Q - 0.2*A - 0.3*M)/0.45;
    weighted = (37.5 - 0.3*M)/0.45;

    if (weighted > standard)
        F = weighted;
    else
        F = standard;
    
    printf("%d", F);
    return 0;
}