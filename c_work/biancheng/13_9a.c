// ============================================================
// 第13章 第9题：统计句子中元音字母个数（函数版）
// 题目：
//   修改第7章编程题10，使其包含如下函数：
//     int compute_vowel_count(const char *sentence);
//   函数返回 sentence 所指向的字符串中元音字母的个数。
// ============================================================

// ============================================================
// * 你的代码（直接微调两处，其余保留）
// ============================================================

#include <stdio.h>
#include <ctype.h>

int compute_vowel_count(const char *sentence);

int main(void)
{
    char ch[100] = {};
    int c, i = 0;

    printf("Enter a sentence: ");

    // ✅ 循环条件正确：读到 EOF 或换行停，且加 i < 99 防越界。
    // ✅ c 用 int 接收 getchar，能正确判 EOF，做对了。
    while ((c = getchar()) != EOF && c != '\n' && i < 99) {
        *(ch + i) = c;   // ✅ 用指针算术写，等价于 ch[i] = c，合法。
        i++;
    }
    *(ch + i) = '\0';    // ✅ 封底，正确。

    int sum = compute_vowel_count(ch);

    // ⚠️ 微调：末尾补 \n。
    //    原代码：printf("Your sentence contains %d vowels.", sum);
    printf("Your sentence contains %d vowels.\n", sum);

    return 0;
}

int compute_vowel_count(const char *sentence)
{
    int sum = 0;

    while (*sentence) {
        // ⚠️ 规范小提醒：这里用 unsigned char n 接收 toupper 的返回值。
        //    toupper 返回 int，赋值给 unsigned char 是窄化转换。
        //    本题场景下安全，因为 toupper 返回值都是 0~255 内的字符值，
        //    但严格说应该用 int n，与 toupper 的返回类型保持一致。
        //    你为什么会这么写：前几题 toupper 参数写过 (unsigned char)，
        //    顺手把返回值类型也写成了 unsigned char，
        //    其实参数和返回值是两个独立的东西：
        //      参数：要洗白成 unsigned char 的值范围；
        //      返回值：toupper 返回 int，不要截成 unsigned char。
        //    已直接改为 int n：
        int n = toupper((unsigned char)*sentence);

        if (n == 'A' || n == 'E' || n == 'I' || n == 'O' || n == 'U')
            sum++;

        sentence++;
    }

    return sum;
}

// ============================================================
// * 批改
// ============================================================
// ✅ 逻辑完全正确，函数原型、循环、toupper 参数转 unsigned char、
//    五个元音判断、sentence++、返回值，全部到位。
//
// ✅ main 里 getchar 用 int c，i < 99 保护，封底 '\0'，
//    都在你之前几题讨论过的要点上，没有再踩。
//
// ✅ 用 *(ch + i) 写字符，是合法的指针算术。
//    没有踩「指针不能反推成数组」的坑——因为 ch 本来就是数组，
//    只是用指针方式访问，属于「数组名可以当指针用」的方向，
//    是允许的。
//
// ⚠️ 微调：printf 末尾补 \n。
//
// ⚠️ 规范小提醒：toupper 返回值应该用 int 接，不是 unsigned char。
//    你写成了 unsigned char n = toupper(...)。
//    参数转 (unsigned char) 是对的，但返回值类型应该保持 int。
//    本题里返回值都是 0~255，unsigned char 装得下，
//    不会截断出错，实际跑对；
//    但严格写法和标准约定是：
//      参数：toupper((unsigned char)*sentence)   —— 洗白参数
//      返回：int n = toupper(...)                —— 保持原类型
//    你为什么会这么写：前面几题 toupper 里总写 (unsigned char)，
//    这次顺手把变量类型也写成了 unsigned char，
//    把「参数洗白」和「返回值类型」混到一起了。
//
// ============================================================
// * 验证
// ============================================================
// 输入 And that's the way it is.
//   元音：A、a、e、a、i、i → 6 个
//   输出 "Your sentence contains 6 vowels."  ✅
//
// 输入 HELLO WORLD
//   元音：E、O、O → 3 个
//   toupper 统一大写，大小写都能统计  ✅
//
// 输入 12345（无字母）
//   元音：0 个
//   输出 "Your sentence contains 0 vowels."  ✅
//
// ============================================================
// 批改总结
// ============================================================
// ✅ 完全正确：函数原型、读取、调用、元音判断、返回值全部到位。
// ✅ 之前几题讨论过的要点（int 接 getchar、i < 99 保护、
//    toupper 参数转 unsigned char）这次都做对了。
// ⚠️ 微调：printf 末尾补 \n。
// ⚠️ 规范小提醒：toupper 返回值应该用 int 接，不是 unsigned char。
//    本场景下 unsigned char 装得下，实际不出错，
//    但标准约定是「参数洗白成 unsigned char，返回值保持 int」。
// ============================================================