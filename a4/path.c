#include <stdio.h>
// #include <assert.h>

int searchNextStep(int row, int col, int m, int n, int a[m][n]){
    // base case: reached the end
    if ((row == m - 1) && (col == n - 1))
        return 1;
    // base case: out of bounds
    if ((row + 1 > m) || (col + 1) > n)
        return 0;
    // base case: no move down or right
    if (a[row + 1][col] == 0 && a[row][col + 1] == 0)
        return 0;
    // recursive case: move down
    if (a[row + 1][col] == 1 && a[row][col + 1] == 0)
        return searchNextStep(row + 1, col, m, n, a);
    // recursive case: move right
    if (a[row + 1][col] == 0 && a[row][col + 1] == 1)
        return searchNextStep(row, col + 1, m, n, a);
    // recursive case: move down and right
    return searchNextStep(row + 1, col, m, n, a) + searchNextStep(row, col + 1, m, n, a);
} // end searchNextStep

int monotonePath(int m, int n, int a[m][n]){
    int paths = searchNextStep(0, 0, m, n, a);
    if (paths > 0)
        return 1;
    return 0;
} // end monotonePath

/*
int main(void){
    //int m = 10;
    //int n = 12;
    int a[][12] = {{1,1,0,0,0,0,0,0,0,0,0,0},
                    {0,1,1,0,0,0,0,0,0,0,0,0},
                    {0,0,1,1,1,1,0,0,0,0,0,0},
                    {0,0,1,0,1,1,0,0,0,0,0,0},
                    {0,1,1,0,0,1,1,0,0,0,0,0},
                    {0,1,0,0,0,0,1,0,0,0,0,0},
                    {0,1,1,0,0,0,1,1,1,0,0,0},
                    {0,0,1,0,0,0,0,0,1,0,0,0},
                    {0,0,1,1,1,1,1,1,1,1,1,0},
                    {0,0,0,0,0,0,0,0,0,0,1,1}
                    };

    // a, but with one entry switched eliminating the monotone path
    int b[10][12] = {{1,1,0,0,0,0,0,0,0,0,0,0},
                        {0,1,1,0,0,0,0,0,0,0,0,0},
                        {0,0,1,1,0,1,0,0,0,0,0,0},
                        {0,0,1,0,0,1,0,0,0,0,0,0},
                        {0,1,1,0,0,1,1,0,0,0,0,0},
                        {0,1,0,0,0,0,1,0,0,0,0,0},
                        {0,1,1,0,0,0,1,1,1,0,0,0},
                        {0,0,1,0,0,0,0,0,1,0,0,0},
                        {0,0,1,1,1,1,1,1,1,1,1,0},
                        {0,0,0,0,0,0,0,0,0,0,1,1}
                        };

    int c[2][2] = {{1, 0}, 
                    {0, 1}};

    //assert (monotonePath(m, n, a));
    //assert (!monotonePath(m, n, b));
    assert (!monotonePath(2, 2, c));
    return 0;
}
*/