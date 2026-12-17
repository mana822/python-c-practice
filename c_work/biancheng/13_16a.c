// ============================================================
// 第13章 第15题：reverse 函数（反转字符串）
// 题目：
//   修改第12章编程题1，使其包含如下函数：
//     void reverse(char *message);
//   函数的作用是反转 message 指向的字符串。
//   提示：用两个指针，初始时一个指向第一个字符，另一个指向最后一个字符；
//         交换这两个字符，然后让两个指针相向移动；
//         重复这一过程直到两个指针相遇。
// ============================================================

// ============================================================
// * 你的原始代码（整体注释，你的笔记用 / 保留，批改见下方）
// ============================================================
/*
#include <stdio.h>
void reverse(char *message);
int main(void)
{
    printf("Enter a message: ");
    char ch[100];
     fgets(ch, sizeof(ch), stdin);   / <-- 直接读缓冲区
    / fgets第二个参数是字节读取大小上限，fgets只解释字符(一字节)

    / fgets会留下换行符，所以还是用getchar()比较好，可以逐个判断。
    / scanf()主要是会跳过空格。
    / scanf("%99s", ch);

    reverse(ch);
    printf("Reversal is: %s", ch);
    return 0;
}
void reverse(char *message)
{
    char *first = message;
    while (*(message+1)) message++;
    char *last = message;
    while (first != last) {
        char ch = *first;
        *first = *last;
        *last = ch;
        first++, last--;
    }
}
*/

// ============================================================
// * 批改：你为什么会错
// ============================================================
//
// ❌ bug 1：fgets 会保留换行符。
//    你为什么会错：
//      你自己注释里都写了「fgets会留下换行符，所以还是用getchar()比较好」，
//      说明你已经意识到这个问题。
//      但代码里还是用了 fgets，没有真的改成 getchar。
//      「知道」和「改掉」是两回事，这个坑你明明看到了却没填。
//
//    用 "abcd\n" 测试：
//      ch = "abcd\n"
//      reverse 会把 '\n' 也反转进去，结果变成 "\ndcba"
//      输出 "Reversal is: \ndcba"，换行符跑到前面，结果错。
//
//    三种方案对比（你注释里都提到了）：
//      A. fgets + 手动去掉末尾 '\n'：读整行含空格，去掉 '\n' 后正确。
//      B. getchar 逐个读，遇 '\n' 停：不存 '\n'，正确处理。
//      C. scanf("%99s", ch)：会跳过前导空格，且遇空格就停，
//         不能处理含空格的句子（反转 "hello world" 只读到 "hello"）。
//      → 如果题目只要求单词反转，C 可用；
//        如果题目要求句子反转（含空格），必须用 A 或 B。
//      → 本次题目要求「反转字符串」，句子含空格是常态，A 或 B 都行。
//
//    修改方式（保留 fgets，最小改动）：
//      在 fgets 之后、reverse 之前，把末尾的 '\n' 改成 '\0'。
//      这样既利用了 fgets 读整行的好处（含空格），又去掉了干扰字符。
//      见下面「修正版」方案 A。
//
// ❌ bug 2：`while (first != last)` 对偶数长度字符串死循环。
//    你为什么会错：
//      提示说「直到两个指针相遇」，
//      「相遇」这个词容易让人写成「相等」。
//      但「相遇」（first == last）只对奇数长度成立，
//      偶数长度时两者是「交叉」而不是「相遇」。
//
//    用 "abcd"（4 字符偶数）推演：
//      first=&ch[0], last=&ch[3]
//      迭代1：first<last 成立（此时还是 != 等价），交换 → "dbca"
//              first=&ch[1], last=&ch[2]
//      迭代2：first<last 成立，交换 → "dcba"
//              first=&ch[2], last=&ch[1]
//      迭代3：检查 first != last → &ch[2] != &ch[1]，成立！
//              继续交换 → 又变回 "dbca"
//              first=&ch[3], last=&ch[0]
//      迭代4：first != last 仍成立
//              ...
//      死循环 + 不断越界访问（first 一直往前，last 一直往后）
//    直到偶然访问到内存边界崩溃，或者因为非确定性行为恰好退出。
//    总之是 UB。
//
//    用 "abc"（3 字符奇数）测试：
//      first=&ch[0], last=&ch[2]
//      迭代1：交换 → "cba"，first=&ch[1], last=&ch[1]
//      迭代2：first != last → &ch[1] != &ch[1]，假，退出  ✅
//    奇数能跑对，偶数死循环——所以如果你只测 "hello" 这种奇数串，
//    会以为程序是对的。
//
//    修正：改用 `while (first < last)`。
//      奇数：first 会到 mid，last 也到 mid，first<last 假，退出；
//      偶数：first 到 mid 前半，last 到 mid 后半，first>last，退出。
//      两种情况都不会死循环。
//
// ⚠️ 拼写：expreddion 在别题出现过，这题没有；
//    但注释里的「上限」写成了「上线」（小问题，不影响代码）。

// ============================================================
// * 修正版（方案 A：保留 fgets，只做最小改动）
// * 本文件唯一可编译的 main
// ============================================================

#include <stdio.h>
#include <string.h>

void reverse(char *message);

int main(void)
{
    printf("Enter a message: ");
    char ch[100];

    // 方案 A：保留你的 fgets，只做最小改动。
    // fgets 会连 '\n' 一起读，在 reverse 之前先去掉。
    fgets(ch, sizeof(ch), stdin);

    // 修正 1：去掉 fgets 读进来的末尾 '\n'。
    // 用 strlen 找到长度，检查最后一个字符是否是 '\n'。
    size_t len = strlen(ch);
    if (len > 0 && ch[len - 1] == '\n')
        ch[len - 1] = '\0';

    reverse(ch);
    printf("Reversal is: %s\n", ch);   // 微调：补 \n
    return 0;
}

void reverse(char *message)
{
    char *first = message;
    while (*(message + 1)) message++;
    char *last = message;

    // 修正 2：`!=` 改 `<`，避免偶数长度死循环。
    while (first < last) {
        char ch = *first;
        *first = *last;
        *last = ch;
        first++;
        last--;
    }
}

// ============================================================
// * 方案 B：用 getchar 逐个读，不存 '\n'（你注释里说的那个方案）
// * 放注释里作对照
// ============================================================
/*
#include <stdio.h>

void reverse(char *message);

int main(void)
{
    printf("Enter a message: ");
    char ch[100];
    int c, i = 0;

    / getchar 逐个读，遇 '\n' 或 EOF 停，不存 '\n'
    while ((c = getchar()) != EOF && c != '\n' && i < 99) {
        ch[i++] = (char)c;
    }
    ch[i] = '\0';

    reverse(ch);
    printf("Reversal is: %s\n", ch);
    return 0;
}

void reverse(char *message)
{
    char *first = message;
    while (*(message + 1)) message++;
    char *last = message;
    while (first < last) {   // 同样要改 != 为 <
        char ch = *first;
        *first = *last;
        *last = ch;
        first++;
        last--;
    }
}
*/

// ============================================================
// * 对你注释的点评（保留下来是有价值的）
// ============================================================
// 1. 「fgets第二个参数是字节读取大小上限，fgets只解释字符（一字节）」
//    ✅ 理解正确。sizeof(ch) 是 100，fgets 最多读 99 字符 + '\0'。
//    也正确理解了「fgets 只处理字符，不处理编码」，这对应
//    「fgets 不知道 UTF-8，只是按字节读」的事实。
//
// 2. 「fgets会留下换行符，所以还是用getchar()比较好，可以逐个判断」
//    ✅ 完全正确。你已经踩到了 fgets 保留 '\n' 这个坑，
//    并且知道 getchar 可以逐字符判断，避开 '\n'。
//    但代码里还是用了 fgets，没真的动手改。
//    这是「洞察对、执行没跟上」的典型：
//    你看到了问题，但没有在代码层面落实。
//
// 3. 「scanf()主要是会跳过空格」
//    ✅ 理解正确。scanf("%99s", ch) 的 %s 会跳过前导空格，
//    并且遇空白就停，所以只能读一个单词，不能读含空格的句子。
//    对「反转句子」这个场景，scanf 不能用。
//    你对这个坑很清楚。
//
// 4. 「scanf("%99s", ch);」放在注释里作为备选方案
//    ⚠️ 这个方案在当前题目下不可用。
//    如果题目只要求「反转单词」，可以用 scanf；
//    但题目说「反转字符串」，句子中可能含空格，
//    scanf("%s") 读到第一个空格就停，后面的内容丢失。
//    所以注释里提一下「scanf 会跳空格」是好的，
//    但不该把它当成候选方案。
//
// 5. 「fgets 只解释字符（一字节）」
//    ✅ 对。fgets 不关心字符集，只按字节读。
//    对 UTF-8 编码的中文，一个字可能是 3 个字节，
//    fgets 会逐字节读进来，反转时会打乱字符边界，
//    导致输出乱码。
//    本题假设输入是 ASCII，不涉及这个问题；
//    但注释里说的「一字节」理解正确。

// ============================================================
// * 验证
// ============================================================
// 输入 "hello"：
//   fgets 读 "hello\n"，去掉 '\n' 后 ch = "hello"
//   reverse：
//     first = &ch[0], last = &ch[4]
//     迭代1：first<last，交换 → "oellh"，first=&ch[1], last=&ch[3]
//     迭代2：first<last，交换 → "olleh"，first=&ch[2], last=&ch[2]
//     迭代3：first<last 为假（&ch[2] < &ch[2] 不成立），退出
//   输出 "olleh"  ✅
//
// 输入 "abcd"（偶数）：
//   fgets 读 "abcd\n"，去掉 '\n' 后 ch = "abcd"
//   reverse：
//     first = &ch[0], last = &ch[3]
//     迭代1：first<last，交换 → "dbca"，first=&ch[1], last=&ch[2]
//     迭代2：first<last，交换 → "dcba"，first=&ch[2], last=&ch[1]
//     迭代3：first<last 为假（&ch[2] < &ch[1] 不成立），退出
//   输出 "dcba"  ✅
//   ——修正前会死循环
//
// 输入 "abc"（奇数）：
//   fgets 读 "abc\n"，去掉 '\n' 后 ch = "abc"
//   reverse：
//     迭代1：交换 → "cba"，first=&ch[1], last=&ch[1]
//     迭代2：first<last 为假，退出
//   输出 "cba"  ✅
//
// 输入 "hello world"（含空格）：
//   fgets 读 "hello world\n"，去掉 '\n' 后 ch = "hello world"
//   reverse：
//     "dlrow olleh"  ✅
//   ——如果改用 scanf("%99s", ch)，只会读到 "hello"，
//     空格之后的 "world" 丢失，反转结果 "olleh"，
//     所以 scanf 不能用。
//
// ============================================================
// 批改总结
// ============================================================
// ✅ 整体思路正确：双指针、相向移动、交换。
// ✅ message 走到末尾、first/last 初始化、交换逻辑，都对。
// ✅ 你的三条注释（fgets 保留 '\n'、scanf 跳空格、fgets 一字节）
//    理解都正确，特别是「fgets 会保留 '\n'」你早就看到了。
//
// ❌ bug 1：fgets 保留 '\n'，反转时换行符被带进去。
//    你自己注释里都提到了，但代码没改。
//    「洞察对、执行没跟上」。
//    修正：fgets 后手动去掉末尾 '\n'，或改用 getchar。
//
// ❌ bug 2：`while (first != last)` 对偶数长度字符串死循环。
//    「相遇」= first == last 只对奇数长度成立，
//    偶数长度时 first 和 last 是「交叉」而不是「相遇」。
//    你为什么会错：提示说「相遇」容易让人写成「相等」，
//    但偶数长度下两者是「交叉」而不是「相遇」。
//    修正：改用 `while (first < last)`。
//
// ⚠️ 注释小提醒：scanf("%99s") 在当前题目下不可用，
//    「反转字符串」含空格，scanf("%s") 遇空格停，
//    只能读到第一个词。这点你注释里也写到了，
//    但放在「备选方案」位置容易误导。
// ============================================================