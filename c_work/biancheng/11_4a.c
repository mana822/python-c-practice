// ============================================================
// 第11章 第4题：把 poker.c 的所有外部变量移到 main，通过参数通信
// 题目：
//   - 所有外部变量移到 main；
//   - 函数通过参数通信；
//   - analyze_hand 需要修改变量 straight、flush、four、three、pairs，
//     所以它需要以指向这些变量的指针作为参数。
// ============================================================

// ! 你的原始代码（整段注释，批改见下方）：
/*
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define NUM_RANKS 13
#define NUM_SUITS 4
#define NUM_CARDS 5

void read_cards(int [], int []);
void analyze_hand(bool *, bool *, bool *, bool *, int *,  int [], int []);
void print_result(bool, bool, bool, bool, int);

int main(void)
{   
    int num_in_rank[NUM_RANKS];
    int num_in_suit[NUM_SUITS];
    bool straight, flush, four, three;
    int pairs;
    for (;;) {
        read_cards(num_in_rank, num_in_suit);
        analyze_hand(&straight, &flush, &four, &three, &pairs, num_in_rank, num_in_suit);
        print_result(straight, flush, four, three, pairs);
    }
}

void read_cards(int num_in_rank[], int num_in_suit[])
{
    bool card_exists[NUM_RANKS][NUM_SUITS];
    char ch, rank_ch, suit_ch;
    int rank, suit;
    bool bad_card;
    int cards_read = 0;
    for (rank = 0; rank < NUM_RANKS; rank++) {
        num_in_rank[rank] = 0;
        for (suit = 0; suit < NUM_SUITS; suit++)
            card_exists[rank][suit] = false;
    }
    for (suit = 0; suit < NUM_SUITS; suit++)
        num_in_suit[suit] = 0;

    while (cards_read < NUM_CARDS) {
        bad_card = false;

        printf("Enter a card: ");
        rank_ch = getchar();
        switch (rank_ch) {
            case '0':       exit(EXIT_SUCCESS);
            case '2':       rank = 0; break;
            case '3':       rank = 1; break;
            case '4':       rank = 2; break;
            case '5':       rank = 3; break;
            case '6':       rank = 4; break;
            case '7':       rank = 5; break;
            case '8':       rank = 6; break;
            case '9':       rank = 7; break;
            case 't': case 'T':       rank = 8; break;
            case 'j': case 'J':       rank = 9; break;
            case 'q': case 'Q':       rank = 10; break;
            case 'k': case 'K':       rank = 11; break;
            case 'a': case 'A':       rank = 12; break;
            default:        bad_card = true;
        }
        rank_ch = getchar();
        switch (rank_ch) {
            case 'c': case 'C': suit = 0; break;
            case 'd': case 'D': suit = 1; break;
            case 'h': case 'H': suit = 2; break;
            case 's': case 'S': suit = 3; break;
            default:            bad_card = true;
        }
        while ((ch = getchar()) != '\n')
            if (ch != ' ')  bad_card = true;
        if (bad_card)
            printf("Bad card; ignored.\n");
        else if (card_exists[rank][suit])
            printf("Duplicate card; ignored.\n");
        else {
            num_in_rank[rank]++;
            num_in_suit[suit]++;
            card_exists[rank][suit] = true;
            cards_read++;
        }
    }
}

void analyze_hand(bool *straight, bool *flush, bool *four, bool *three, int *pairs, int num_in_rank[], int num_in_suit[])
{
    int rank, suit;
    *straight = false;
    *flush = false;
    *four = false;
    *three = false;
    *pairs = 0;

    for (suit = 0; suit < NUM_SUITS; suit++)
        if (num_in_suit[suit] == NUM_CARDS)
            *flush = true;

    rank = 0;
    while (num_in_rank[rank] == 0) rank++;
    for (; rank < NUM_RANKS && num_in_rank[rank] > 0; rank++)
        if (rank == NUM_CARDS) {
            *straight = true;
            return;
        }

    for (rank = 0; rank < NUM_RANKS; rank++) {
        if (num_in_rank[rank] == 4) *four = true;
        if (num_in_rank[rank] == 3) *three = true;
        if (num_in_rank[rank] == 2) (*pairs)++;
    }
}
void print_result(bool straight, bool flush, bool four, bool three, int pairs)
{
    if (straight && flush)        printf("Straight flush");
    else if (four)                printf("Four of a kind");
    else if (three && pairs == 1) printf("Full house");
    else if (flush)               printf("Flush");
    else if (straight)            printf("Straight");
    else if (three)               printf("Three of a kind");
    else if (pairs == 2)          printf("Two pairs");
    else if (pairs == 1)          printf("Pair");
    else                          printf("High card");

    printf("\n\n");
}
*/

// ============================================================
// * 批改：
// ============================================================

// ✅ 符合题目的部分：
// 1. 所有外部变量都移到了 main，声明为局部变量。
// 2. read_cards 接收两个数组参数，在内部初始化并读牌，正确。
// 3. analyze_hand 接收五个指针用于写回 straight/flush/four/three/pairs，
//    接收两个数组用于读取计数，签名符合题目要求。
// 4. print_result 接收五个值，正确。
// 5. main 的调用顺序和传参方式正确。
// 6. flush 判断、four/three/pairs 统计正确。

// ❌ 错误 1：read_cards 里第二个 getchar 赋给了 rank_ch，应该赋给 suit_ch。
//
//    rank_ch = getchar();   // 第一次读点数，正确
//    ...
//    rank_ch = getchar();   // 第二次读花色，却写成了 rank_ch
//    switch (rank_ch) { ... }  // 这里判断的是花色字符
//
//    因为 rank_ch 是 char，第二次赋值覆盖了原来的点数，switch 判断的
//    确实是刚读入的花色字符，所以功能上“碰巧能跑”。
//    但 suit_ch 声明了却从未使用，编译器会给警告，
//    而且变量名和实际含义不符，容易误导。
//    正确应写成：
//      suit_ch = getchar();
//      switch (suit_ch) { ... }

// ❌ 错误 2：analyze_hand 的 straight 判断完全错误。
//
//    你写的：
//      rank = 0;
//      while (num_in_rank[rank] == 0) rank++;
//      for (; rank < NUM_RANKS && num_in_rank[rank] > 0; rank++)
//          if (rank == NUM_CARDS) {
//              *straight = true;
//              return;
//          }
//
//    问题：
//    rank 是“点数下标”（0~12），不是“连续点数个数”。
//    if (rank == NUM_CARDS) 意思是“点数下标 == 5”，
//    只有第一个非零点数恰好是下标 5 时才成立。
//
//    举例：
//      手牌 5,6,7,8,9 → 点数下标 3,4,5,6,7，
//      第一个非零下标是 3，for 循环到 rank=5 时成立，
//      恰好误打误撞判成顺子。
//      手牌 2,3,4,5,6 → 点数下标 0,1,2,3,4，
//      rank 从 0 到 4，永远不等于 5，判成非顺子，漏判。
//      手牌 10,J,Q,K,A → 点数下标 8,9,10,11,12，
//      rank 从 8 到 12，永远不等于 5，判成非顺子，漏判。
//
//    正确做法：统计“连续非零点数的个数”，再和 NUM_CARDS 比较。
//    原书 poker.c 的写法是：
//      int num_consec = 0;
//      rank = 0;
//      while (num_in_rank[rank] == 0) rank++;
//      for (; rank < NUM_RANKS && num_in_rank[rank] > 0; rank++)
//          num_consec++;
//      if (num_consec == NUM_CARDS) {
//          straight = true;
//          return;
//      }
//
//    这里 num_consec 是计数器，和 NUM_CARDS 比较，才是正确的顺子判断。

// ⚠️ 警告（原书也有，题目没要求改，不判错）：
// 1. while ((ch = getchar()) != '\n') 没有判 EOF，
//    输入流提前结束时可能死循环。
// 2. analyze_hand 里 while (num_in_rank[rank] == 0) rank++
//    没有边界检查，前提是至少有一张牌，本题总是满足。
// 3. ch 用 char 接收 getchar 返回值，严格说应为 int，
//    但原书就是这么写的，本题不判错。

// ============================================================
// * 正确版本（本文件唯一可运行的 main）：
// * 只修两处：
//   1. read_cards 第二次 getchar 赋给 suit_ch；
//   2. analyze_hand 用 num_consec 统计连续非零点数个数。
// ============================================================

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define NUM_RANKS 13
#define NUM_SUITS 4
#define NUM_CARDS 5

void read_cards(int num_in_rank[], int num_in_suit[]);
void analyze_hand(bool *straight, bool *flush, bool *four, bool *three,
                  int *pairs, int num_in_rank[], int num_in_suit[]);
void print_result(bool straight, bool flush, bool four, bool three, int pairs);

int main(void)
{
    int num_in_rank[NUM_RANKS];
    int num_in_suit[NUM_SUITS];
    bool straight, flush, four, three;
    int pairs;

    for (;;) {
        read_cards(num_in_rank, num_in_suit);
        analyze_hand(&straight, &flush, &four, &three, &pairs,
                     num_in_rank, num_in_suit);
        print_result(straight, flush, four, three, pairs);
    }
}

void read_cards(int num_in_rank[], int num_in_suit[])
{
    bool card_exists[NUM_RANKS][NUM_SUITS];
    char ch, rank_ch, suit_ch;
    int rank, suit;
    bool bad_card;
    int cards_read = 0;

    for (rank = 0; rank < NUM_RANKS; rank++) {
        num_in_rank[rank] = 0;
        for (suit = 0; suit < NUM_SUITS; suit++)
            card_exists[rank][suit] = false;
    }
    for (suit = 0; suit < NUM_SUITS; suit++)
        num_in_suit[suit] = 0;

    while (cards_read < NUM_CARDS) {
        bad_card = false;

        printf("Enter a card: ");
        rank_ch = getchar();
        switch (rank_ch) {
            case '0':           exit(EXIT_SUCCESS);
            case '2': rank = 0;  break;
            case '3': rank = 1;  break;
            case '4': rank = 2;  break;
            case '5': rank = 3;  break;
            case '6': rank = 4;  break;
            case '7': rank = 5;  break;
            case '8': rank = 6;  break;
            case '9': rank = 7;  break;
            case 't': case 'T': rank = 8;  break;
            case 'j': case 'J': rank = 9;  break;
            case 'q': case 'Q': rank = 10; break;
            case 'k': case 'K': rank = 11; break;
            case 'a': case 'A': rank = 12; break;
            default:            bad_card = true;
        }

        // 修正：第二个字符是花色，存到 suit_ch，不是 rank_ch。
        suit_ch = getchar();
        switch (suit_ch) {
            case 'c': case 'C': suit = 0; break;
            case 'd': case 'D': suit = 1; break;
            case 'h': case 'H': suit = 2; break;
            case 's': case 'S': suit = 3; break;
            default:            bad_card = true;
        }

        while ((ch = getchar()) != '\n')
            if (ch != ' ')
                bad_card = true;

        if (bad_card)
            printf("Bad card; ignored.\n");
        else if (card_exists[rank][suit])
            printf("Duplicate card; ignored.\n");
        else {
            num_in_rank[rank]++;
            num_in_suit[suit]++;
            card_exists[rank][suit] = true;
            cards_read++;
        }
    }
}

void analyze_hand(bool *straight, bool *flush, bool *four, bool *three,
                  int *pairs, int num_in_rank[], int num_in_suit[])
{
    int rank, suit;
    int num_consec = 0;

    *straight = false;
    *flush = false;
    *four = false;
    *three = false;
    *pairs = 0;

    // 同花
    for (suit = 0; suit < NUM_SUITS; suit++)
        if (num_in_suit[suit] == NUM_CARDS)
            *flush = true;

    // 顺子：统计连续非零点数的个数
    rank = 0;
    while (num_in_rank[rank] == 0)
        rank++;
    for (; rank < NUM_RANKS && num_in_rank[rank] > 0; rank++)
        num_consec++;

    if (num_consec == NUM_CARDS) {
        *straight = true;
        return;
    }

    // 四条、三条、对子
    for (rank = 0; rank < NUM_RANKS; rank++) {
        if (num_in_rank[rank] == 4) *four = true;
        if (num_in_rank[rank] == 3) *three = true;
        if (num_in_rank[rank] == 2) (*pairs)++;
    }
}

void print_result(bool straight, bool flush, bool four, bool three, int pairs)
{
    if (straight && flush)        printf("Straight flush");
    else if (four)                printf("Four of a kind");
    else if (three && pairs == 1) printf("Full house");
    else if (flush)               printf("Flush");
    else if (straight)            printf("Straight");
    else if (three)               printf("Three of a kind");
    else if (pairs == 2)          printf("Two pairs");
    else if (pairs == 1)          printf("Pair");
    else                          printf("High card");

    printf("\n\n");
}

// ============================================================
// * 验证：
// ============================================================
// 输入 5 张同花 2,3,4,5,6：
//   num_consec 统计为 5，straight = true
//   flush 也为 true，输出 Straight flush  ✅
//
// 输入 5 张不同花 10,J,Q,K,A：
//   num_consec 统计为 5，straight = true
//   输出 Straight  ✅
//
// 输入 5,5,5,5,9：
//   num_consec = 1，不是顺子
//   num_in_rank[3] == 4，four = true
//   输出 Four of a kind  ✅
//
// ============================================================
// * 批改总结：
// ============================================================
// ✅ 符合题目要求：外部变量全部移到 main，函数通过参数通信，
//    analyze_hand 用指针写回五个结果，print_result 接收五个值。
//
// ❌ 错误 1：read_cards 第二次 getchar 赋给了 rank_ch，
//    应该赋给 suit_ch。suit_ch 声明了却从未使用。
//    虽然功能上碰巧能跑，但变量名错误，编译器会警告。
//
// ❌ 错误 2：analyze_hand 的 straight 判断完全错误。
//    应该用 num_consec 统计连续非零点数的个数，再和 NUM_CARDS 比较；
//    你写成了 if (rank == NUM_CARDS)，只有第一个非零点数恰好是下标 5 时才成立，
//    大多数顺子会漏判，非顺子也可能误判。
//
// ✅ flush、four、three、pairs 的统计正确。
// ✅ main、print_result、函数签名和传参方式都正确。
//
// ⚠️ 原书也存在但不判错的小点：
//    - while 读行尾没判 EOF；
//    - 找第一个非零点数没做边界检查；
//    - ch 用 char 接收 getchar 返回值。
//    这些都是原书 poker.c 的写法，题目没要求改。
// ============================================================