#include <stdio.h>
#define NUM 10
int main(void)
{
    int num[NUM][NUM];

    for (int i = 0; i < NUM; i++) {
        num[i][0] = 1, num[i][i] = 1;
        if (i >= 2) {
            for (int m = 1; m < i; m++) 
                num[i][m] = num[i-1][m-1] + num[i-1][m];
        }
    }
    for (int i = 0; i < NUM; i++) {
        for (int m = 0; m <= 9 - i; m++) printf("  ");
        for (int n = 0; n <= i; n++)
            printf("%4d", num[i][n]);
        printf("\n");
    }
    return 0;
}