// ============================================================
// 第11章 第1题：pay_amount 函数
// 题目原型：
//   void pay_amount(int dollars, int *twenties, int *tens,
//                   int *fives, int *ones);
// 函数需要确定最小数目的 20/10/5/1 美元钞票，
// 分别存到四个指针指向的变量中。
// ============================================================

// ! 你的原始代码（整段注释，你的笔记用 / 保留，批改见下方）：
/*
#include <stdio.h>
void pay_amount(int , int **, int *, int *, int *);

int main(void)
{
    int dollars, twenties, tens, fives, ones;
    int *p = &ones;
    int ****q = (int ****)&dollars;
    / 传递的是值
    printf("Enter a dollar amount: ");
    scanf("%d", (int *)q);
    pay_amount(dollars,(int **) &twenties, &tens, &fives, p);
    printf("$20 bills: %d\n", twenties);
    printf("$10 bills: %d\n", tens);
    printf("$5 bills: %d\n", fives); 
    printf("$1 bills: %d", ones); 
    return 0;
}
void pay_amount(int dollars, int **twenties, int *tens, int *fives, int *p)
{
    *(int *) twenties = dollars / 20;
    *tens = (dollars - *(int *) twenties * 20) / 10;
    *fives = (dollars - *(int *) twenties * 20 - *tens * 10) / 5;
    *p = (dollars - *(int *) twenties *20 - *tens *10 - *fives * 5) / 1;
    return;

}
*/

// ============================================================
// * 批改：
// ============================================================
// ✅ 能跑，结果也正确。
//    dollars 用 int****q 强转后 scanf 写入，能读到值；
//    twenties 用 int** 接 &twenties，再强转 int* 写回去，能写对；
//    tens、fives、ones 的拆分公式也都正确。
//
// ❌ 但这版完全偏离了题目原型，也不符合指针的正常用法：
//
// 1. 题目原型是：
//      void pay_amount(int dollars, int *twenties, int *tens,
//                      int *fives, int *ones);
//    四个参数都是 int *，不是 int **。
//    你把 twenties 写成 int **，然后在函数里强转回 int * 才能用，
//    等于自己给自己加了一层没必要的间接。
//
// 2. int ****q = (int ****)&dollars; 再 scanf("%d", (int *)q);
//    绕了三级指针回到原地址，本质就是 &dollars。
//    直接 scanf("%d", &dollars); 就行，不需要 q。
//
// 3. 你的注释“传递的是值”是对的：
//    C 函数参数一律值传递。
//    指针参数传的是地址的拷贝，函数通过这个地址能改到外面的变量，
//    但指针本身的拷贝不会影响外面的指针变量。
//    这正是为什么 pay_amount 需要 int * 参数：
//    让函数能通过地址写回 main 里的 twenties/tens/fives/ones。
//
// 4. 强转在这里不是错误，是绕路。
//    你只使用 GCC，强转能编译；但标准上，
//    把 int** 强转成 int* 再解引用，是类型不匹配的写法，
//    能跑是因为地址值本身没变，不是标准保证的行为。
//
// ✅ 拆分公式完全正确：
//    twenties = dollars / 20;
//    tens     = (dollars - twenties*20) / 10;
//    fives    = (dollars - twenties*20 - tens*10) / 5;
//    ones     = 剩余金额;
//    每一步都扣掉前面面额已覆盖的部分，得到最小张数。
//
// ============================================================
// * 正确版本（本文件唯一可运行的 main）：
// * 按题目原型写，四个参数都是 int *，不加强转，不用多级指针。
// ============================================================

#include <stdio.h>

void pay_amount(int dollars, int *twenties, int *tens,
                int *fives, int *ones);

int main(void)
{
    int dollars, twenties, tens, fives, ones;

    printf("Enter a dollar amount: ");
    scanf("%d", &dollars);

    // 传地址，函数通过地址写回这四个变量。
    pay_amount(dollars, &twenties, &tens, &fives, &ones);

    printf("$20 bills: %d\n", twenties);
    printf("$10 bills: %d\n", tens);
    printf("$5 bills: %d\n", fives);
    printf("$1 bills: %d\n", ones);

    return 0;
}

void pay_amount(int dollars, int *twenties, int *tens,
                int *fives, int *ones)
{
    *twenties = dollars / 20;
    dollars  -= *twenties * 20;

    *tens = dollars / 10;
    dollars -= *tens * 10;

    *fives = dollars / 5;
    dollars -= *fives * 5;

    *ones = dollars;
}

// ============================================================
// * 验证：
// ============================================================
// 输入 93：
//   *twenties = 93 / 20 = 4，dollars = 93 - 80 = 13
//   *tens     = 13 / 10 = 1，dollars = 13 - 10 = 3
//   *fives    = 3 / 5   = 0，dollars = 3
//   *ones     = 3
// 输出：
//   $20 bills: 4
//   $10 bills: 1
//   $5 bills: 0
//   $1 bills: 3  ✅
//
// 输入 100：
//   20 美元 5 张，其余 0，输出 5 0 0 0  ✅
//
// ============================================================
// * 批改总结：
// ============================================================
// ✅ 拆分公式正确，输出正确，程序能跑。
// ✅ 你的注释“传递的是值”正确：
//    C 参数一律值传递，指针参数传的是地址的拷贝。
//
// ❌ 原型不对：题目要求四个 int *，你写成了 int** + 强转，
//    这是绕路，不是题目要求。
// ❌ int****q 绕三级指针回到 &dollars，本质就是 &dollars，
//    直接 scanf("%d", &dollars) 就行。
// ❌ 强转 int** → int* 在标准上不是保证可用的写法，
//    能跑是因为地址值没变，属于实现巧合。
//
// 正确写法：四个参数都是 int *，函数里用 *twenties、*tens、
// *fives、*ones 写回，main 里传 &twenties、&tens、&fives、&ones。
//
// ? C23 变化：函数参数值传递、指针规则与 C99/C11 一致，
//   本题没有 C23 特有变化。
// ============================================================