// ============================================================
// 第13章 第1题：找出一组单词中“最小”和“最大”单词
// 题目：
//   用户输入单词，根据字典顺序决定排在最前面和最后面的单词。
//   当用户输入 4 个字母的单词时，程序停止读入。
//   假设所有单词都不超过 20 个字母。
//   提示：用 smallest_word 和 largest_word 记录，
//         每次输入新单词用 strcmp 比较，strcpy 保存，
//         用 strlen 判断是否输入了 4 个字母的单词。
// ============================================================

#include <stdio.h>
#include <string.h>

int main(void)
{
    char Smallest[21] = {};
    char Largest[21] = {};

    // ❌ 错误：ch 用 char 接收 getchar 返回值。
    //    getchar 返回 int，为了能表示 EOF(-1)。
    //    无符号 char 时 EOF 会截断成 255，ch != EOF 永远为真。
    //    原代码：
    //    int i = 0;
    //    char str[21] = {}, ch;
    //    正解：
    int i = 0;
    char str[21] = {};
    int ch;

    printf("Enter word: ");
    ch = getchar();
    // ✅ 补充：while 条件加 i < 20，防止超长输入越界。
    //    原代码：while (ch != EOF && ch != '\n')
    //    补充后：
    while (ch != EOF && ch != '\n' && i < 20) {
        str[i++] = (char)ch;
        ch = getchar();
    }
    str[i] = '\0';
    strcpy(Smallest, str);
    strcpy(Largest, str);

    // ❌ 错误：第一个单词读完没有检查长度是否为 4。
    //    题目说“每读一个 4 字母单词就停”，
    //    第一个单词也可能是 4 字母，应该读完就停。
    //    原代码直接进入 for，会多读一个单词。
    //    你为什么会漏：写第一个单词时只想着“初始化”，
    //    没把“4 字母停止”这个条件带过来。
    //    这条条件不属于“后续循环”，属于“每读一个单词之后”。
    //    正解：在这里加长度检查，4 字母直接输出并返回。
    if (strlen(str) == 4) {
        printf("Smallest word: %s\n", Smallest);
        printf("Largest word: %s\n", Largest);
        return 0;
    }

    for (; ;) {
        // ⚠️ 警告：循环内重新声明 int i 和 char str[21]，
        //    遮蔽了外层的同名变量。能跑，因为每次清零干净，
        //    但外层 i、str 只用来读第一个单词，后面被遮蔽，
        //    读代码时容易混淆。
        //    可以改成复用外层变量：
        //      i = 0;
        //      str[0] = '\0';
        //    这里保留你的原写法，不强制改，只提醒。
        int i = 0;
        char str[21] = {};
        // ❌ 同上：这里的 ch 也应是 int。原代码 char ch 改成 int ch。
        int ch;

        printf("Enter word: ");
        ch = getchar();
        // ✅ 补充：循环条件加 i < 20。
        while (ch != EOF && ch != '\n' && i < 20) {
            str[i++] = (char)ch;
            ch = getchar();
        }
        str[i] = '\0';

        // ✅ 你的注释正确：strcmp 非零即真，必须和 0 比。
        if (strcmp(str, Largest) > 0)
            strcpy(Largest, str);
        else if (strcmp(Smallest, str) > 0)
            strcpy(Smallest, str);

        if (strlen(str) == 4)
            break;
    }

    printf("Smallest word: %s\n", Smallest);
    // ❌ 错误：work 应为 word，且末尾缺 \n。
    //    原代码：
    //    printf("Largest work: %s", Largest);
    //    正解：
    printf("Largest word: %s\n", Largest);

    return 0;
}

// ============================================================
// * 原代码上改了哪些地方（对照上面标注）
// ============================================================
// 1. 两处 `char ch;` 改成 `int ch;`
//    getchar 返回 int，char 装不下 EOF，无符号 char 时判断失效。
//
// 2. 两处 while 条件补 `i < 20`
//    题目假设不超过 20 个字母，但代码不设限时超长输入会越界写。
//
// 3. 第一个单词读完后补长度检查
//    if (strlen(str) == 4) { 输出; return 0; }
//    否则第一个单词就是 4 字母时会多读一个。
//
// 4. `printf("Largest work: %s", Largest);`
//    改成 `printf("Largest word: %s\n", Largest);`
//    work 是拼写错误，末尾补 \n。
//
// ============================================================
// * 批改
// ============================================================
// ✅ 整体思路正确：
//    - 读第一个单词，用 strcpy 初始化 Smallest 和 Largest。
//    - 后续每个单词与 Largest、Smallest 比较，更新。
//    - 用 strlen == 4 判断停止。
//    - else if 逻辑正确：一个单词不可能同时比 Largest 大又比 Smallest 小，
//      所以 else if 不会漏更新 Smallest。
//    - 你的注释“非零就是真，容易出错”提醒得对，
//      strcmp 返回值非零即真，必须和 0 比较。
//
// ❌ 错误 1：第一个单词没有检查 4 字母长度。
//    你为什么会漏：写第一个单词时只想着初始化，
//    没把“4 字母停止”带过来。
//
// ❌ 错误 2：char ch 接收 getchar 返回值，
//    无符号 char 时 EOF 被截断，判断失效。
//
// ⚠️ 警告 1：循环内重新声明 i 和 str，遮蔽外层变量，能跑但易混。
// ⚠️ 警告 2：读单词没限制 i < 20，超长输入越界。
// ⚠️ 警告 3：printf 里 work 应为 word，且缺 \n。
//
// ============================================================
// * 验证
// ============================================================
// 输入：dog, zebra, rabbit, catfish, walrus, cat, fish
//   Smallest = "cat"，Largest = "zebra"  ✅
//
// 输入：fish（第一个就是 4 字母）
//   修正后直接输出 fish / fish 并返回  ✅
//   原代码会继续读第二个单词，这是 bug。
// ============================================================