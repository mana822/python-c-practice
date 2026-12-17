// ============================================================
// 第13章 第16题：is_palindrome 函数（回文判断）
// 题目：
//   修改第12章编程题2，使其包含如下函数：
//     bool is_palindrome(const char *message);
//   如果 message 指向的字符串是回文，函数返回 true。
// ============================================================

// ============================================================
// * 你的代码（直接改两处 off-by-one，其余保留）
// ============================================================

#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>

bool is_palindrome(const char *message);

int main(void)
{
    char list[100] = {}, *p = list;
    printf("Enter a message: ");
    int ch;

    while ((ch = getchar()) != EOF && ch != '\n') {
        if (!isalpha(ch)) continue;   // ✅ 非字母跳过，正确。
        // ✅ isalpha(ch)：ch 从 getchar 来，已排除 EOF 和 '\n'，
        //    值域在 0~255，直接传 isalpha 安全，不需要转 unsigned char。
        // ✅ tolower((unsigned char)ch)：转 unsigned char 再传，正确。

        // ❌ off-by-one：`p < list + 100` 应为 `p < list + 99`。
        //    你为什么会错：
        //      看到 list[100] 就以为「下标 0~99 都合法」，
        //      所以写 p < list + 100 作为边界。
        //      这没错，但忘了循环结束后还要写 *p = '\0'。
        //      p = list + 100 时，*p = '\0' 写到 list[100]——越界。
        //    边界应该是「给 '\0' 留一个位置」：
        //      p < list + 99
        //      → p 最多到 list + 98，*p++ 后 p = list + 99
        //      → *p = '\0' 写到 list[99]，合法。
        if (p < list + 99)
            *p++ = tolower((unsigned char)ch);
    }
    *p = '\0';

    if (is_palindrome(list))
        printf("Palindrome\n");
    else
        printf("Not a palindrome\n");

    return 0;
}

bool is_palindrome(const char *message)
{
    const char *first = message;

    // ✅ message 走到最后一个非零字符，正确。
    //    对空字符串 ""：*(message+1) 是 '\0'，不进循环，message 停在 '\0'。
    //    对 "a"：*(message+1) 是 '\0'，message 停在 'a'。
    //    对 "aba"：走到最后一个 'a'。
    while (*(message + 1)) message++;
    const char *last = message;

    // ❌ 用 `<=` 导致空字符串和单字符时构造越界指针（UB）。
    //    你为什么会错：
    //      提示「直到两个指针相遇」+ 你写 `<=` 让「相遇」也算进循环，
    //      出发点是让中间那个字符也参与比较，逻辑上不错。
    //      但「相遇」那一次交换后，first++ 和 last-- 会让两个指针
    //      各自越过对方一格：
    //        单字符 "a"：first=last=&'a'，比较后 first=&'a'+1，last=&'a'-1
    //          last = &'a' - 1 越过 name 开头，标准上是 UB
    //        空字符串 ""：first=last=&'\0'，比较后 first=&'\0'+1，
    //          last=&'\0'-1 越过 name 开头，标准上是 UB
    //      结果上依然返回 true（正确），但构造越界指针本身是 UB。
    //
    //    改法：`<=` 改 `<`。
    //      单字符 "a"：first=last=&'a'，first<last 假，不进循环，返回 true。
    //      空字符串 ""：first=last=&'\0'，first<last 假，返回 true。
    //      偶数 "aa"：first=&a[0], last=&a[1]，first<last 真，比较后
    //                first=&a[1], last=&a[0]，first<last 假，返回 true。
    //      奇数 "aba"：first=&a[0], last=&a[2]，比较 'a'=='a' 后
    //                 first=&a[1], last=&a[1]，first<last 假，返回 true。
    //      中间的字符（如 "aba" 的 'b'）不参与比较，无影响。
    while (first < last) {
        if (*first != *last)
            return false;
        first++;
        last--;
    }

    return true;
}

// ============================================================
// * 批改
// ============================================================
// ✅ 整体思路正确：
//    - main 里 isalpha 过滤非字母、tolower 统一小写、指针 p 推进存字符。
//    - is_palindrome 用 first、last 相向移动比较。
//    - 空字符串、单字符、奇数长度、偶数长度 都能正确处理。
//    - isalpha(ch) 直接传不转 unsigned char，因为 ch 从 getchar 来且已排除 EOF。
//    - tolower((unsigned char)ch) 转 unsigned char 再传，正确。
//
// ❌ off-by-one bug 1：`p < list + 100` 应为 `p < list + 99`。
//    循环结束后 `*p = '\0'` 会越界写到 list[100]。
//    你为什么会错：
//      看到 list[100] 以为「下标 0~99 都合法」，所以写 p < list + 100。
//      但忘了循环外还要写 *p = '\0'，要给 '\0' 留一格。
//    修正：`p < list + 99`。
//
// ❌ off-by-one bug 2：`while (first <= last)` 应为 `while (first < last)`。
//    单字符或空字符串时，第一次比较后 first++ 和 last-- 会让 last
//    指向 name 开头之前，构造越界指针（UB）。
//    你为什么会错：
//      提示「相遇」+ 用 `<=` 让中间字符也参与比较，逻辑上不错，
//      但「相遇」那一次交换后 first++、last-- 各自越过对方，
//      对单字符和空串就构造了 `&name[-1]` 的越界指针。
//    修正：`first < last`。
//    中间字符（如 "aba" 的 'b'）不参与比较，无影响。
//
// ✅ 其他都对：
//    - ch 用 int 接 getchar，能判 EOF。
//    - isalpha(ch) 直接传，因为 ch 已排除 EOF 且在 0~255。
//    - tolower 参数转 unsigned char，正确。
//    - 循环结束后 *p = '\0' 封底，正确。
//
// ⚠️ 微调：两个 printf 末尾补 \n。
// ⚠️ 拼写：is_palindrome 函数的拼写正确，问题不在拼写。
//
// ============================================================
// * 验证
// ============================================================
// 输入 "He lived as a devil, eh?"：
//   main 过滤非字母、转小写 → list = "helivedasadevileh"
//   is_palindrome：
//     first=&list[0], last=&list[17]（长度 18）
//     逐对比较，全相等
//     到中间 first=&list[8], last=&list[9]（first<last 真），比较后
//     first=&list[9], last=&list[8]（first<last 假），退出
//   返回 true → Palindrome  ✅
//
// 输入 "Madam, I am Adam."：
//   main → list = "madamiamadam"
//   is_palindrome：
//     first=&list[0], last=&list[12]（长度 13）
//     比较前 6 对，全相等
//     到中间 first=last=&list[6]（first<last 假），退出
//   返回 true → Palindrome  ✅
//
// 输入 "abcd"：
//   main → list = "abcd"
//   is_palindrome：
//     first=&list[0], last=&list[3]
//     比较 'a' != 'd' → 返回 false → Not a palindrome  ✅
//
// 输入 "a"（单字符）：
//   main → list = "a"
//   is_palindrome：
//     first=last=&list[0]
//     first<last 假，不进循环
//   返回 true → Palindrome  ✅
//   ——修正前 `<=` 会构造 last=&list[-1] 的越界指针（UB）
//
// 输入 ""（空字符串，直接按回车）：
//   main → list = ""（list[0] = '\0'）
//   is_palindrome：
//     first=last=&list[0]
//     first<last 假，不进循环
//   返回 true → Palindrome  ✅
//   ——修正前 `<=` 会构造 last=&list[-1] 的越界指针（UB）
//
// 输入 99 个 'a'：
//   main → list = "aaa...a"（99 个 a + '\0'）
//   p 存 99 个字符，p = list + 99，*p = '\0' 写到 list[99]  ✅
//   is_palindrome → true  ✅
//
// 输入 100 个 'a'：
//   修正前：p 存 100 个到 list[0..99]，p = list + 100，*p = '\0' 越界  ❌
//   修正后：p 存 99 个到 list[0..98]，p = list + 99，*p = '\0' 写 list[99]  ✅
//
// ============================================================
// 批改总结
// ============================================================
// ✅ 整体思路正确：isalpha 过滤 + tolower 统一 + 双指针相向比较。
// ✅ isalpha(ch) 直接传不转 unsigned char，因为 ch 从 getchar 来且已排除 EOF。
// ✅ tolower 参数转 unsigned char，正确。
// ✅ 双指针相向移动、交换、退出，逻辑正确。
//
// ❌ off-by-one bug 1：`p < list + 100` → `p < list + 99`。
//    循环结束后 *p = '\0' 写到 list[100]，越界。
//    你为什么会错：看到 list[100] 以为 0~99 都合法，
//    忘了还要给 '\0' 留一格。
//
// ❌ off-by-one bug 2：`while (first <= last)` → `while (first < last)`。
//    单字符和空字符串时，first++ / last-- 会让 last 指向 name 之前，
//    构造越界指针（UB）。
//    你为什么会错：用 `<=` 让中间字符也参与比较，逻辑没错，
//    但「相遇」那一次交换后 first++ 和 last-- 各自越过对方，
//    对单字符和空串就构造了 &name[-1]。
//
// ⚠️ 微调：两个 printf 末尾补 \n。
// ============================================================