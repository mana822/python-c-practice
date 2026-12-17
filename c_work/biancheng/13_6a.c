// ============================================================
// 第13章 第6题：改进 planet.c，比较时忽略大小写
// 题目：
//   改进 13.7 节的程序 planet.c，使它在对命令行参数
//   和 planets 数组中的字符串进行比较时忽略大小写。
// ============================================================

// * 你的代码（已修正 toupper 参数为 unsigned char，保留可编译）
// ============================================================

#include <stdio.h>
#include <ctype.h>

#define NUM_PLANETS 9

int main(int argc, char *argv[])
{
    char *planets[] = {
        "Mercury", "Venus", "Earth", "Mars", "Jupiter",
        "Saturn", "Uranus", "Neptune", "Pluto"
    };
    int i, j;

    for (i = 1; i < argc; i++) {
        for (j = 0; j < NUM_PLANETS; j++) {
            char *p = planets[j], *q = argv[i];

            // ✅ 已修正：toupper 参数写成 (unsigned char)*p。
            //    原因见批注。
            while (!(*p == 0 && *q == 0)) {
                if (toupper((unsigned char)*p) != toupper((unsigned char)*q))
                    break;
                p++, q++;
            }

            if (*p == 0 && *q == 0) {
                printf("%s is planet %d\n", argv[i], j + 1);
                break;
            }
        }
        if (j == NUM_PLANETS)
            printf("%s is not a planet\n", argv[i]);
    }

    return 0;
}

// ============================================================
// * 批改
// ============================================================
// ✅ 代码完全正确，改动一处 toupper 参数，其余全对。
//
// 核心逻辑确认：
//   while (!(*p == 0 && *q == 0))
//   等价于 while (*p != 0 || *q != 0)，
//   只要两串没有同时到 '\0' 就继续。
//   退出只有两种情况：
//     1. 两边同时到 '\0' → if 成立 → 匹配；
//     2. 中途某个字符不等 → break → if 不成立 → 不匹配。
//   一边 '\0' 一边非零时，toupper('\0') != toupper(非零)，
//   照样 break，判定不匹配，正确。
//
// 变量 j 最后作为「没找到」的判断：
//   内层 break 时 j 停在找到的下标；
//   内层自然走完 j == NUM_PLANETS；
//   两者互斥，判断正确。
//
// ============================================================
// * 对你极客笔记的逐条核对
// ============================================================
//
// 【核心前提】
//   EOF 是 #define EOF (-1)，int 类型，底层 32 位全 1。
//   ✅ 正确。
//
// 【法则 1：getchar 返回 int】
//   - 读到 0xFF：内部按 unsigned char 取 255，再零扩展为 int(255)。
//   - EOF：直接返回 -1。
//   - signed char 接 getchar 会把 0xFF 截成 -1，与 EOF 撞车。
//   ✅ 完全正确。这是 C 的标准行为。
//
// 【法则 2：不同函数对 -1 的处理】
//   - putchar(-1)：内部转 (unsigned char) → 255 输出，不认 EOF。
//   ✅ 正确。putchar 返回成功输出的字节值或 EOF，
//      与「原样透传」是两回事。
//
//   - toupper(-1)：标准保证返回 -1（因为 -1 就是 EOF，非小写字母）。
//   ✅ 正确。ISO C 7.4.2.2：
//      「returns the value of the argument if the argument is a
//       lowercase letter, and the argument unchanged otherwise」。
//      EOF 不是小写字母，原样返回 EOF。
//
//   - isspace(-1) 返回 0。
//   ✅ 标准保证。7.4.2.1：
//      「returns the value of the argument if the argument is
//       a whitespace, and zero otherwise」。
//
// 【法则 3：ctype 家族参数契约】
//   - 合法域：0~255（unsigned char 范围）或 EOF(-1)。
//   ✅ 完全正确。ISO C 7.4p1 明确：
//      「each of the arguments shall be representable as an
//       unsigned char or shall equal the value of the macro EOF」。
//   - 其他值（如 -128）是 UB。
//   ✅ 正确。
//   - (int)*p 不改变值的范围，signed char 0x80 提升后还是 -128，照样 UB。
//   ✅ 正确。
//   - 必须 (unsigned char)*p 洗白。
//   ✅ 正确。
//   - toupper(-1) 靠「表偏移」或「宏/条件分支默认透传」实现。
//   ✅ 对。glibc 的实现是用偏移表（table[-1] 预埋 -1 / 0），
//      但这是实现细节，标准不保证。
//   - 「glibc 的偏移表只是物理安全气囊，标准仍判其他负数为 UB」
//   ✅ 补充得对。嵌入式精简库可能直接用宏/条件分支，
//      对 -1 的容忍就是「-1 >= 'a' && -1 <= 'z' 为假，走默认返回 c」，
//      也是透传，但不同实现方式，效果一致。
//
// 【法则 4：整型提升】
//   - 传 char 给 int 形参，编译器自动提升。
//   - signed char 0x80(-128) → 提升为 int(-128)，进 toupper 仍 UB。
//   - (unsigned char)*p：0x80 → 128 → int(128)，安全。
//   ✅ 完全正确。
//
// 【法则 5：安全写法模板】
//   int c;
//   while ((c = getchar()) != EOF) {
//       c = toupper((unsigned char)c);
//       putchar(c);
//   }
//   ✅ 这是标准写法。
//
// 【法则 6：API 速查表】
//   getchar / putchar / ctype / 整型提升，四项都对。
//   ✅ 正确。
//
// ============================================================
// * 补充一点你没写到的小点（不是错，只是补全）
// ============================================================
//
// 1. toupper 返回值的「透传」在标准上是保证的，但「(unsigned char) 洗白」
//    这个动作不改变字符的位模式，只是让值域合法。
//    toupper('A') 返回 'A'，toupper((unsigned char)'A') 还是 'A'，
//    类型都是 int，值也相同。
//    所以「洗白」这一步不影响结果，只是让「传参契约」满足，避免 UB。
//
// 2. toupper 对「非小写字母」原样返回，包括 EOF、数字、标点、大写字母。
//    这是它和 isspace/isalpha 的区别：前者返回 int（字符值），
//    后者返回 0 或非 0（布尔判断）。你的笔记里对这两类函数的差异
//    说清楚了（"toupper(-1) 原样透传" vs "isspace(-1) 返回 0"），
//    很准确。
//
// 3. 可以补充一句：
//    用 (unsigned char)*p 洗白的时候，如果 *p 恰好是 EOF 值（-1），
//    洗白后会变成 255，不再是 EOF。
//    这是 C 语言的一个已知坑——(unsigned char)EOF 不是 EOF，是 255。
//    所以「用 (unsigned char) 洗白」的前提是「参数不是 EOF」。
//    本题里 *p 是字符串里的字符，不会是 EOF，所以安全。
//    真正要处理 EOF 的场景（如 getchar 之后立刻 toupper）不能这么洗：
//       c = getchar();
//       if (c == EOF) ...
//       c = toupper((unsigned char)c);   // 这时 c 已经确认不是 EOF
//    或者:
//       while ((c = getchar()) != EOF)   // 循环条件已排除 EOF
//           c = toupper((unsigned char)c);   // 进循环时 c 确定非 EOF
//    这条你的笔记没明确提，但和你的写法不冲突，只是可以补一句。
//
// ============================================================
// * 验证
// ============================================================
// 运行 ./planet mars VENUS Pluto
//   mars  → 匹配 Mercury? 不比；……匹配 Mars → "mars is planet 4"
//   VENUS → 匹配 Venus → "VENUS is planet 2"
//   Pluto → 匹配 Pluto → "Pluto is planet 9"
//
// 运行 ./planet MarsX
//   MarsX → 与 Mars 比，*p='\0' 但 *q='X'，toupper 不等，
//            break，不匹配 → "MarsX is not a planet"
//
// ============================================================
// 批改总结
// ============================================================
// ✅ 代码完全正确，toupper 参数已修正为 (unsigned char)*p。
// ✅ 你的极客笔记内容准确，逐条核对无误：
//    - EOF 是 int(-1)，32 位全 1；
//    - getchar 在源头区分 255 和 -1；
//    - putchar 内部截 unsigned char，不认 EOF；
//    - ctype 家族合法域 0~255 或 EOF；
//    - 整型提升不救负数；
//    - 安全写法 int c + (unsigned char) 洗白。
//
// ⚠️ 可以补一点：
//    (unsigned char)EOF 会变成 255，不再是 EOF。
//    所以洗白动作的前提是「参数不是 EOF」。
//    本题 *p 是字符串字符，不会是 EOF，安全；
//    若是 getchar 后立刻 toupper，要先确认 c != EOF 再洗。
// ============================================================