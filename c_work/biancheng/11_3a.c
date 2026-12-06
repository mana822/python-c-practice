// ============================================================
// 第11章 第3题：用 reduce 函数把分数化为最简形式
// 题目：
//   void reduce(int numerator, int denominator,
//               int *reduced_numerator,
//               int *reduced_denominator);
//   用欧几里得算法求 GCD，再把分子分母都除以 GCD。
// ============================================================

// * 你的代码（逻辑正确，保留原样，在原处标注）：
#include <stdio.h>

void reduce(int numerator, int denominator,
            int *reduced_numerator,
            int *reduced_denominator);

int main(void)
{
    int numerator, denominator;
    int reduced_numerator, reduced_denominator;

    printf("Enter a fraction: ");
    scanf("%d/%d", &numerator, &denominator);

    // ✅ 传地址，函数通过指针写回两个结果，符合题目要求。
    reduce(numerator, denominator, &reduced_numerator, &reduced_denominator);

    printf("In lowest terms: %d/%d\n", reduced_numerator, reduced_denominator);

    return 0;
}

void reduce(int numerator, int denominator,
            int *reduced_numerator,
            int *reduced_denominator)
{
    int a;
    int b = numerator;     // 保存原始分子
    int c = denominator;   // 保存原始分母

    // ✅ 欧几里得算法，循环结束时 numerator 就是 GCD。
    while (denominator != 0) {
        a = numerator % denominator;
        numerator = denominator;
        denominator = a;
    }

    // ✅ 分子分母同除 GCD，得到最简形式。
    *reduced_numerator = b / numerator;
    *reduced_denominator = c / numerator;
}

// ============================================================
// 批改总结：
// ============================================================
// ✅ 完全正确。
//
// 逐项核对：
// ✅ 函数原型与题目一致。
// ✅ main 传 &reduced_numerator、&reduced_denominator，
//    函数通过指针写回，符合题目要求。
// ✅ 用 b、c 保存原始分子分母，因为欧几里得循环会修改 numerator、denominator，
//    不保存就无法约分。这个处理正确。
// ✅ 欧几里得算法正确：a = numerator % denominator，
//    numerator = denominator，denominator = a。
//    循环结束时 numerator 就是 GCD。
// ✅ 约分 *reduced_numerator = b / numerator、
//    *reduced_denominator = c / numerator，正确。
//
// ⚠️ 小提醒（不是错误）：
//   1. 变量名 b、c 可以改成 orig_num、orig_den，
//      含义更清楚，但不是错误。
//   2. 如果输入 0/0，GCD 为 0，b / numerator 会除零，
//      是未定义行为。题目通常默认分母不为 0、分子分母合法，
//      所以不加检查也能过；想更稳可以加：
//        if (numerator == 0 || denominator == 0) { ... }
//      但本题没要求，不改也完全正确。
//   3. 如果输入的是负分数，比如 -6/12，
//      欧几里得算法在 C 里对负数的处理会让结果可能带负号在分母上，
//      题目示例都是正数，不涉及负数，不需要处理。
//
// ? C23 变化：函数参数值传递、指针规则与 C99/C11 一致，
//   本题没有 C23 特有变化。
// ============================================================