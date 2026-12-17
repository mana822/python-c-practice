// ============================================================
// 第13章 第8题：Scrabble 单词值（函数版）
// 题目：
//   修改第7章编程题5，使其包含如下函数：
//     int compute_scrabble_value(const char *word);
//   函数返回 word 所指向字符串的拼字值。
// ============================================================

// ============================================================
// * 你的代码（直接改三处，其余保留）
// ============================================================

#include <stdio.h>
#include <ctype.h>

int compute_scrabble_value(const char *word);

int main(void)
{
    int i = 0;
    char ch[100] = {};
    // ⚠️ 微调：char c 改为 int c。
    //    getchar 返回 int，为了能表示 EOF(-1)。
    //    这里虽然读到 '\n' 就停，实际不会碰到 EOF，
    //    但严格说应该用 int，避免无符号 char 时 EOF 被截断成 255。
    //    原代码：char c;
    int c;

    printf("Enter a word: ");
    // ⚠️ 微调：循环条件加 i < 99，防止超长输入越界写。
    //    原代码：while ((c = getchar()) != EOF && c != '\n')
    while ((c = getchar()) != EOF && c != '\n' && i < 99) {
        ch[i++] = (char)c;
    }
    ch[i] = '\0';

    int sum = compute_scrabble_value(ch);

    // ❌ 错误：拼写错误，Srabble 应为 Scrabble。
    //    你为什么会错：手快打漏了一个 c。
    //    原代码：printf("Srabble value: %d", sum);
    // ⚠️ 微调：末尾补 \n。
    printf("Scrabble value: %d\n", sum);

    return 0;
}

int compute_scrabble_value(const char *word)
{
    int sum = 0;

    // ✅ 循环条件正确：*word != '\0' 时继续。
    while (*word) {
        // ✅ toupper 参数转 unsigned char，正确。
        //    安全处理负值 char，不会 UB。
        switch (toupper((unsigned char)*word)) {
            case 'A': case 'E': case 'I': case 'L': case 'N':
            case 'O': case 'R': case 'S': case 'T': case 'U':
                sum += 1; break;

            case 'D': case 'G':
                sum += 2; break;

            case 'B': case 'C': case 'M': case 'P':
                sum += 3; break;

            case 'F': case 'H': case 'V': case 'W': case 'Y':
                sum += 4; break;

            case 'K':
                sum += 5; break;

            case 'J': case 'X':
                sum += 8; break;

            case 'Q': case 'Z':
                sum += 10; break;

            default:
                // * 非字母字符（空格、标点等）直接跳过，不计分。
                // * 这里用 continue 和 break 效果一样，
                // * 因为 switch 后面没有其他代码。
                // * 用 break 语义更直观：跳出 switch，继续下一轮 while。
                break;
        }
        word++;   // ✅ 每轮前进一格，正确。
    }

    return sum;
}

// ============================================================
// * 批改
// ============================================================
// ✅ 逻辑完全正确：
//    - 函数原型与题目一致：int compute_scrabble_value(const char *word);
//    - 逐字符遍历，toupper 统一大写，switch 分组计分，全对。
//    - 分组和面值核对无误：
//        1 分：A E I L N O R S T U
//        2 分：D G
//        3 分：B C M P
//        4 分：F H V W Y
//        5 分：K
//        8 分：J X
//       10 分：Q Z
//    - default 跳过非字母，正确。
//    - word++ 放在 switch 之后，每轮前进，不会漏或重。
//    - 你的注释对 default 里 break 与 continue 效果相同的说明正确。
//
// ❌ 错误 1：printf 拼写错误，"Srabble" 应为 "Scrabble"。
//    你为什么会错：手快漏打一个 c。
//
// ❌ 错误 2：char c 接收 getchar 返回值。
//    getchar 返回 int，为了能表示 EOF(-1)。
//    这里读到 '\n' 就停，实际不会碰 EOF，所以能跑，
//    但严格说应该用 int c。
//    你之前 getchar 场景都用了 int，这次漏了。
//
// ⚠️ 微调 1：ch[100] 没有上限检查。
//    输入超过 99 个字符，i 会越界写 ch。
//    已加 i < 99 保护。
//
// ⚠️ 微调 2：printf 末尾补 \n。
//
// ============================================================
// * 验证
// ============================================================
// 输入 pitfall：
//   p=3, i=1, t=1, f=4, a=1, l=1, l=1
//   3+1+1+4+1+1+1 = 12
//   输出 "Scrabble value: 12"  ✅
//
// 输入 Hello（大小写混合）：
//   H=4, e=1, l=1, l=1, o=1 → 8
//   输出 "Scrabble value: 8"  ✅
//
// 输入 "a1b!" （非字母混入）：
//   a=1, b=3, '1' 和 '!' 被 default 跳过 → 4
//   输出 "Scrabble value: 4"  ✅
//
// ============================================================
// 批改总结
// ============================================================
// ✅ 逻辑完全正确：函数原型、toupper 用法、switch 分组、
//    word++ 位置、default 跳过、注释，全部到位。
// ❌ 错误 1："Srabble" → "Scrabble"，漏打一个 c。
// ❌ 错误 2：char c 接收 getchar 返回值，应改 int c。
// ⚠️ 微调 1：ch[100] 加 i < 99 保护，防超长输入越界。
// ⚠️ 微调 2：printf 末尾补 \n。
// ============================================================