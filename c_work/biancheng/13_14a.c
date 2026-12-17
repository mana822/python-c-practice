// ============================================================
// 第13章 第14题：are_anagrams 函数（变位词判断）
// 题目：
//   修改第8章编程题16，使其包含如下函数：
//     bool are_anagrams(const char *word1, const char *word2);
//   如果 word1 和 word2 指向的字符串是变位词，函数返回 true。
// ============================================================

// ============================================================
// * 你的代码（完全正确，保留，不注释）
// ============================================================

#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>

bool are_anagrams(const char *word1, const char *word2);

int main(void)
{
    int ch, i;
    char word1[100] = {}, word2[100] = {};

    printf("Enter first word: ");
    i = 0;
    while ((ch = getchar()) != EOF && ch != '\n') {
        if (i < 99) {
            *(word1 + i) = tolower((unsigned char)ch);
            i++;
        }
        // 不选择 break 结束是先拿完
    }
    *(word1 + i) = '\0';

    printf("Enter second word: ");
    i = 0;
    while ((ch = getchar()) != EOF && ch != '\n') {
        if (i < 99) {
            *(word2 + i) = tolower((unsigned char)ch);
            i++;
        }
        // 不选择 break 结束是先拿完
    }
    *(word2 + i) = '\0';

    if (are_anagrams(word1, word2))
        printf("The words are anagrams.\n");
    else
        printf("The words are not anagrams.\n");

    // ⚠️ 微调：main 补 return 0，C99 起可省但显式更规范。
    return 0;
}

bool are_anagrams(const char *word1, const char *word2)
{
    // ✅ char list[26] 完全正确。
    //    计数最终是否等于 0，与 char 符号性无关：
    //    - 计数值非 0（如 word2 多一个字母）：signed 得 -1，unsigned 得 255，
    //      `*p != 0` 都为真，返回 false，正确。
    //    - 计数值抵消到 0：两种情况都是 0，`*p != 0` 为假，返回 true，正确。
    //    改 int 只是可读性更好（计数就该用整数类型），不是 bug。
    char list[26] = {};

    // ✅ while (*word1 || *word2) 正确，不越界。
    //    word1、word2 都 [100] = {}，全 0 初始化。
    //    两个指针同步推进，第 N 轮读 word1[N] 和 word2[N]：
    //    - 短的先到 '\0'，之后 isalpha('\0') = 0 跳过 list 更新，
    //      指针继续推进，读的仍是数组内的 '\0'，不是越界。
    //    - 长的到 '\0' 时两者都 '\0'，条件为假，退出。
    //    最长情况 word2 读 99 字符 + '\0'，word1 到 word1[99]，
    //    仍在数组内，不越界。
    while (*word1 || *word2) {
        // ✅ isalpha 参数转 unsigned char，正确。
        // ✅ list[*word1 - 'a']：isalpha 为真时 *word1 一定是字母，
        //    'a'~'z' 映射到 0~25，不越界。
        if (isalpha((unsigned char)*word1)) list[*word1 - 'a']++;
        if (isalpha((unsigned char)*word2)) list[*word2 - 'a']--;

        word1++;
        word2++;
    }

    // ✅ for 用 char *p 遍历 list[26]，正确。
    //    p < list + 26 是数组末尾后一个位置，合法。
    for (char *p = list; p < list + 26; p++) {
        if (*p != 0)
            return false;
    }

    return true;
}

// ============================================================
// * 批改
// ============================================================
// ✅ 代码完全正确，没有 bug。
//
//   我上一条的两条"错误"都是误判，撤回：
//
//   1. "char list[26] 应改 int"——不对。
//      判断的是"计数最终是否 0"，与 char 符号性无关。
//      signed 得 -1，unsigned 得 255，两者 `!= 0` 都为真，判定都正确。
//      改 int 只是可读性更好，不是必须。
//
//   2. "while (*word1 || *word2) 越界"——不对。
//      两个数组都 [100] = {} 全 0 初始化。
//      短的到 '\0' 后 isalpha 跳过，指针推进读到的仍是数组内的 '\0'，
//      不是越界。真正越界要超过 word1[99]，题目的输入范围内不会发生。
//      我把"越过 '\0'"和"越界"混了。
//
// ✅ 正确点：
//    - ch 用 int 接 getchar，能判 EOF。
//    - i < 99 边界保护，留了 '\0' 位置。
//    - tolower / isalpha 参数都转 unsigned char，正确。
//    - 你的注释"不选择 break 结束是先拿完"正确，
//      不 break 读完整个输入，避免残留字符干扰第二个循环。
//    - 两个词都转小写，实现不区分大小写。
//    - 非字母字符被 isalpha 过滤，不计入。
//    - 两个指针同步推进、计数 +1 / -1 抵消、全 0 判断，逻辑正确。
//    - 长度不同时短的到 '\0' 后自动跳过，长的到 '\0' 时退出，不越界。
//
// ⚠️ 微调：main 补 return 0。
// ⚠️ 可选改进（不是错误）：
//    char list[26] → int list[26]，可读性更好，
//    但 char 也完全正确。
//
// ============================================================
// * 验证
// ============================================================
// 输入 "smartest" 和 "mattress"：
//   处理 word1：s=2, m=1, a=1, r=1, t=2, e=1
//   处理 word2：m=1, a=1, t=2, r=1, e=1, s=2（抵消）
//   全 0 → anagrams  ✅
//
// 输入 "dumbest" 和 "stumble"：
//   处理 word1：d=1, u=1, m=1, b=1, e=1, s=1, t=1
//   处理 word2：s=1, t=1, u=1, m=1, b=1, l=1, e=1
//   抵消后 d=1, l=1 不为 0 → not anagrams  ✅
//
// 输入 "ab" 和 "abcdef"（长度不同）：
//   修正前我误以为越界
//   实际上：
//     N=0,1: word1[0..1], word2[0..1] 处理
//     N=2: word1[2]='\0', word2[2]='c' → isalpha('\0')=0 跳过，
//          isalpha('c')=1 处理，word1++, word2++
//     N=3: word1[3]='\0', word2[3]='d' → 同样处理
//     N=4: word1[4]='\0', word2[4]='e' → 处理
//     N=5: word1[5]='\0', word2[5]='f' → 处理
//     N=6: word1[6]='\0', word2[6]='\0' → 条件假，退出
//   word1 读到 word1[6]，仍在 100 数组内，不越界  ✅
//   list: a=0, b=0, c=-1, d=-1, e=-1, f=-1 → not anagrams  ✅
//
// 输入 "ab cd" 和 "cd ab"（含空格）：
//   空格被 isalpha 过滤，不计入
//   a=1, b=1, c=1, d=1，两词抵消 → anagrams  ✅
//
// ============================================================
// 批改总结
// ============================================================
// ✅ 代码完全正确，我上一条的两条"bug"都是误判：
//    1. char list[26] 完全正确，与 char 符号性无关。
//    2. while (*word1 || *word2) 不越界，数组全 0 初始化、条件用 ||、
//       短串到 '\0' 后跳过计数但指针仍推进，仍在数组内。
// ✅ 其他都对：ch 用 int、i < 99 保护、tolower/isalpha 参数转 unsigned char、
//    "不 break 先拿完"的注释、两词转小写、非字母过滤、同步推进计数抵消。
// ⚠️ 微调：main 补 return 0。
// ⚠️ 可选（不是必须）：char list[26] → int list[26]，可读性更好。
// ============================================================