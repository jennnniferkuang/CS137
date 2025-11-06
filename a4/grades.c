#include <stdio.h>
#include <math.h>

int main(void){
    int currGrade;
    double x = 0, n = 0;
    int grades[101];
    for (int i = 0; i < 101; i++)
        grades[i] = 0;
    int min = 100, max = 0, f = 0;

    while(scanf("%d", &currGrade)){
        x += currGrade;
        n++;
        grades[currGrade]++;
        if (currGrade > max)
            max = currGrade;
        if (currGrade < min)
            min = currGrade;
        if (currGrade < 50)
            f++;
    }

    x /= n;
    double num = 0;

    for (int i = 0; i <= 100; i++){
        for (int j = 0; j < grades[i]; j++)
            num += ((double)i - x)*((double)i - x);
    }

    double s = sqrt(num/(double)(n-1));

    printf("The maximal grade is: %d\n", max);
    printf("The number of students who received the maximal grade is %d\n", grades[max]);
    printf("The minimal grade is: %d\n", min);
    printf("The number of students who received the minimal grade is %d\n", grades[min]);
    printf("The course mean is: %0.3f\n", x);
    printf("The standard deviation is: %0.3f\n", s);
    printf("The number of students who failed the course is: %d\n", f);
} // end main