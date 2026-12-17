// ============================================================
// 第13章 第7题：用字符串指针数组取代 switch 实现两位数转英文
// 题目：
//   修改第5章编程题11，用字符串指针数组取代 switch 语句。
//   例如把数字用作下标，从包含 "twenty"、"thirty" 等字符串的数组中搜索。
// ============================================================

// ============================================================
// * 你的代码（直接改一处 bug，其余保留）
// ============================================================

#include <stdio.h>

int main(void)
{
    // ❌ bug：char *p[9] 但初始化器有 10 个元素！
    //    ten, eleven, twelve, thirteen, fourteen,
    //    fifteen, sixteen, seventeen, eighteen, nineteen
    //    是 10 个字符串。
    //    你为什么会错：
    //    你应该是按 "ten" 到 "nineteen" 数了个数，
    //    但 10~19 一共 10 个数（含 10 和 19），
    //    数的时候把 10 或 19 漏数了，写成了 9。
    //    正解：改成 char *p[10]。
    char *p[10] = {
        "ten", "eleven", "twelve", "thirteen", "fourteen",
        "fifteen", "sixteen", "seventeen", "eighteen", "nineteen"
    };
    char *q[8] = {
        "twenty", "thirty", "forty", "fifty",
        "sixty", "seventy", "eighty", "ninety"
    };
    char *r[9] = {
        "one", "two", "three", "four", "five",
        "six", "seven", "eight", "nine"
    };
    int num1, num2;

    printf("Enter a two-digit number: ");
    scanf("%1d%1d", &num1, &num2);

    printf("You entered the number ");

    if (num1 == 1)
        printf("%s.", p[num2]);
    else if (num2 != 0)
        printf("%s-%s.", q[num1 - 2], r[num2 - 1]);
    else
        printf("%s.", q[num1 - 2]);

    return 0;
}

// ============================================================
// * 批改
// ============================================================
// ✅ 逻辑完全正确：
//    - num1 == 1：p[num2] 取 ten~nineteen，正确。
//      num2 是 0~9，p[0]="ten"、p[9]="nineteen"，对应 10~19。
//    - num1 != 1 且 num2 != 0：q[num1-2] 取十位词，r[num2-1] 取个位词，
//      中间加 "-"，正确。
//      num1 = 2 → q[0] = "twenty"；num1 = 9 → q[7] = "ninety"。
//      num2 = 1 → r[0] = "one"；num2 = 9 → r[8] = "nine"。
//    - num1 != 1 且 num2 == 0：只取十位词加 "."，正确。
//    - scanf("%1d%1d", ...) 逐位读，正确。
//    - 输出格式与题目示例一致："You entered the number forty-five."
//
// ❌ 唯一 bug：char *p[9] 应为 char *p[10]。
//    初始化器 10 个元素塞进 9 大小的数组，是编译错误（excess elements）。
//    你为什么会错：按 "ten" 到 "nineteen" 数数时数漏了一位，
//    写成了 9。10~19 是 10 个数，数组大小应为 10。
//
// ⚠️ 可改进（不是错误）：
//    变量名 p、q、r 不够直观，建议改成：
//      p → teens（10~19  Teen）
//      q → tens（20~90 十位）
//      r → ones（1~9 个位）
//    不改也能跑，只是可读性差。
//
// ⚠️ 提醒：题目要求「用字符串指针数组取代 switch」，
//    你的写法正是这个思路：数组 + 下标，替代 case 分支。
//    这道题的用意是让你体会「数据驱动」替代「控制流」，
//    你把 r、q、p 三个数组分别对应个位、十位、十几，
//    用 num1/num2 当索引，完全符合题意。

// ============================================================
// * 验证
// ============================================================
// 输入 45：
//   num1=4, num2=5
//   num1 != 1，num2 != 0
//   q[2] = "forty"，r[4] = "five"
//   输出 "You entered the number forty-five."  ✅
//
// 输入 17：
//   num1=1, num2=7
//   p[7] = "seventeen"
//   输出 "You entered the number seventeen."  ✅
//
// 输入 40：
//   num1=4, num2=0
//   num2 == 0
//   q[2] = "forty"
//   输出 "You entered the number forty."  ✅
//
// 输入 10：
//   num1=1, num2=0
//   p[0] = "ten"
//   输出 "You entered the number ten."  ✅
//
// 输入 99：
//   q[7] = "ninety"，r[8] = "nine"
//   输出 "You entered the number ninety-nine."  ✅

// ============================================================
// 批改总结
// ============================================================
// ✅ 逻辑完全正确：数组 + 下标替代 switch，符合题意。
//    num1/num2 的三个分支（十几、几十几、整十）判断都对，
//    下标换算（num1-2、num2-1、num2）都对。
// ❌ 唯一 bug：char *p[9] 应为 char *p[10]。
//    10~19 是 10 个数，你数漏了一位，数组开小了，
//    编译器会报 excess elements in array initializer。
// ⚠️ 可改进：变量名 p、q、r 改成 teens、tens、ones 更直观。
// ============================================================