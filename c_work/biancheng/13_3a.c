// ============================================================
// 第13章 第3题：deal.c 显示牌的全名
// 题目：
//   显示出牌的全名，如 "Seven of clubs"、"Ace of spades"。
//   提示：用指向字符串的指针的数组来替换数组 rank_code 和数组 suit_code。
// ============================================================

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SUITS 4
#define NUM_RANKS 13

int main(void)
{
    // ⚠️ 警告：变量名 int_hand 拼写奇怪，读起来像 "int hand"。
    //    建议改成 in_hand，表示"在手里"。不改也能跑。
    bool int_hand[NUM_SUITS][NUM_RANKS] = {false};
    int num_cards, rank, suit;

    // ❌ 错误 1：题目要求“用指向字符串的指针的数组”，
    //    你用的是二维字符数组 const char rank_code[NUM_RANKS][10]。
    //    功能上等价，但不符合题目指定的实现方式。
    //    题目原话是“用指向字符串的指针的数组来替换数组 rank_code 和 suit_code”，
    //    即应该是 const char *rank_code[]，不是 const char rank_code[][10]。
    //    原代码：
    //    const char rank_code[NUM_RANKS][10] = {"One", "Two", "Three", "Four", "Five",
    //        "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King"};
    //    const char suit_code[NUM_SUITS][10] = {"clubs", "diamonds", "hearts", "spades"};
    //
    //    ❌ 错误 2：rank_code 里第一个是 "One"，应该是 "Ace"。
    //    扑克牌面是 A、2、3、…、10、J、Q、K，不是 1。
    //    题目示例里也是 "Ace of spades"，不是 "One of spades"。
    //
    //    ✅ 正解：改成指针数组，同时把 "One" 改为 "Ace"。
    const char *rank_code[NUM_RANKS] = {
        "Ace", "Two", "Three", "Four", "Five", "Six", "Seven",
        "Eight", "Nine", "Ten", "Jack", "Queen", "King"
    };
    const char *suit_code[NUM_SUITS] = {
        "clubs", "diamonds", "hearts", "spades"
    };

    // ✅ 你的注释正确：
    //    srand 只接收 32 位无符号整数，time(NULL) 获取当前系统时间，按秒计数。
    srand((unsigned) time(NULL));

    printf("Enter number of cards in hand: ");
    scanf("%d", &num_cards);
    printf("Your hand:\n");

    while (num_cards > 0) {
        // ✅ 你的注释正确：
        //    rand() 返回巨大的伪随机数，用取模限制在范围内。
        suit = rand() % NUM_SUITS;
        rank = rand() % NUM_RANKS;

        // ✅ 你的注释正确：
        //    if 语句就算抽到重复的，下面的自增也不进行，没有遗漏或增加。
        if (!int_hand[suit][rank]) {
            int_hand[suit][rank] = true;
            num_cards--;      // 与上面的循环条件对应
            printf("%s of %s\n", rank_code[rank], suit_code[suit]);
        }
    }

    printf("\n");
    return 0;
}

// ============================================================
// * 批改
// ============================================================
// ✅ 整体思路正确：
//    - 用二维 bool 数组 in_hand 记录已抽到的牌，避免重复。
//    - 抽到重复时 num_cards 不减，循环继续。
//    - 抽到新牌时 num_cards--，循环计数正确。
//    - rand() % N 取模限制范围，正确。
//    - srand 用 time(NULL) 作为种子，正确。
//    - 你的注释：srand、time、rand、取模、if 判定不重复，
//      全部理解正确。
//
// ❌ 错误 1：用二维字符数组而不是指针数组。
//    题目明确要求“用指向字符串的指针的数组来替换 rank_code 和 suit_code”，
//    即 const char *rank_code[]，不是 const char rank_code[][10]。
//    你为什么会错：二维数组也能实现同样的输出，功能等价，
//    但没注意题目指定的实现方式。
//
// ❌ 错误 2："One" 应为 "Ace"。
//    扑克牌面是 A、2、3、…、K，不是 1。
//    你为什么会错：按 "1、2、3" 的顺序去写 rank_code，
//    忘了扑克牌的 A 对应 1 但名字是 Ace。
//
// ⚠️ 警告：变量名 int_hand 拼写奇怪，建议改成 in_hand。
//
// ============================================================
// * 修改后完整对照
// ============================================================
// 原：
//   const char rank_code[NUM_RANKS][10] = {"One", "Two", ..., "King"};
//   const char suit_code[NUM_SUITS][10] = {"clubs", "diamonds", "hearts", "spades"};
// 改：
//   const char *rank_code[NUM_RANKS] = {"Ace", "Two", ..., "King"};
//   const char *suit_code[NUM_SUITS] = {"clubs", "diamonds", "hearts", "spades"};
//
// 为什么改成指针数组：
//   1. 题目明确要求。
//   2. 指针数组每项只存一个地址（8 字节），不额外复制字符串内容；
//      二维数组每行固定 10 字节，浪费空间，且限制长度不能超过 9。
//   3. "Ace of spades" 这类名字长度不同，指针数组更灵活。
//
// ============================================================
// * 验证
// ============================================================
// 输入 5：
//   Your hand:
//   Seven of clubs
//   Two of spades
//   Five of diamonds
//   Ace of spades
//   Two of hearts
//   与题目示例一致  ✅
// ============================================================