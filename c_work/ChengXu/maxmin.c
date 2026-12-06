#include <stdio.h>
#define N 10
void max_min(int a[], int n, int *max, int *min);      // <-- 要指针，可以传递指针，也可以传递地址，因为都是要传值副本，所以并无什么区别
int main(void)
{
    int b[N], i, big, small;
    printf("Enter %d numbers: ", N);
    for (i = 0; i < N; i++)
        scanf("%d", &b[i]);
    max_min(b, N, &big, &small);

    printf("Largest: %d\n", big);
    printf("Smallest: %d\n", small);

    return 0;
}
void max_min(int a[], int n, int *max, int *min)      // <-- 自己的指针地址在自己函数里面
{
    int i;
    *max = *min = a[0];    // <-- 先拿一个出来，因为是指针，直接写就是值(对应着地址，所以解引用)
    for (i = 1; i < n; i++) {     // <-- 从后依次比，谁大谁占位置
        if (a[i] > *max)
            *max = a[i];
        else if (a[i] < *min)
            *min = a[i];
    }
}