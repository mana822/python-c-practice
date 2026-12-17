// ============================================================
// 第13章 第14题：evaluate_RPN_expression 函数
// 题目：
//   修改第10章编程题6，使其包含如下函数：
//     int evaluate_RPN_expression(const char *expression);
//   函数返回 expression 指向的 RPN 表达式的值。
// ============================================================

// ============================================================
// * 你的原始代码（整体注释，你的笔记用 / 保留，批改见下方）
// ============================================================
/*
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define STACK_SIZE  100
char stack[STACK_SIZE];
int top = 0;

int evaluate_RPN_expression(const char *expression);
void make_empty(void)
{
    top = 0;
}

bool is_empty(void)
{
    return top == 0;
}

bool is_full(void)
{
    return top == STACK_SIZE;
}

void stack_overflow(void)
{
    printf("Expression is too complex\n");
    exit(EXIT_FAILURE);
}

void stack_underflow(void)
{
    printf("Not enough operands in expression\n");
    exit(EXIT_FAILURE);
}

void push(int value)
{
    if (is_full()) stack_overflow();
    stack[top++] = value;
}

int pop(void)
{
    if (is_empty()) stack_underflow();
    return stack[--top];
}

int main(void)
{
    for (;;) {
    / 我们用死循环，将关键代码转移至外部函数，这时结束就在他身上
    printf("Enter an RPN expreddion: ");
    int sum = evaluate_RPN_expression(stack);
    printf("Value of expression: %d\n", sum);
    }
    return 0;

}
/ 因为都是个位数我们用char
int evaluate_RPN_expression(const char *expression)
{
    char ch;
    / 因为是循环调用，每次清空栈。(其实只要对的上，栈每次都会清空)
    make_empty();
    / scanf跳过空白符
    / 我们排除了EOF这个必须退出的还有一个应该退出返回的'='，注意后续用判断区别对待
    while ((scanf(" %c", &ch)) == 1 && ch != '=') {
        if (ch >= '1' && ch <= '9') push(ch - '0');
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            int right = pop();
            int left = pop();
            int result;
            switch (ch) {
                case '+': result = left + right; break;
                case '-': result = left - right; break;
                case '*': result = left * right; break;
                case '/': result = left / right; break;
                default:  result = 0; break;
            }
            push(result);
        }
        else exit(-1);    / 进来的如果不是要的，直接推出了
    }
    if (ch == '=') return pop();  / 如果是'='正常退出，那么正常返回值
    else exit(-1);       / 如果是异常，那么直接返回
}
*/

// ============================================================
// * 批改：你为什么会错
// ============================================================

// ❌ bug 1：`char stack[STACK_SIZE]` 应为 `int stack[STACK_SIZE]`。
//    你为什么会错：
//      你的注释写「因为都是个位数我们用 char」，
//      只看了「操作数是个位数」，忘了栈里存的是「中间结果」。
//    反例："9 9 * 9 * ="
//      9*9 = 81，push(81)，signed char 装得下 81
//      81*9 = 729，push(729)，signed char 溢出，截断成 217 → 有符号解释 -39
//      return pop() 得到 -39，不是 729。
//    栈必须存 int，中间结果才不会被截断。

// ❌ bug 2：main 把 stack 传给 evaluate_RPN_expression，无意义。
//    函数签名是 `const char *expression`，参数应该是一个 RPN 表达式字符串。
//    你把栈传过去，函数里又不用这个参数（全程 scanf 从 stdin 读），
//    参数形同虚设。
//    你为什么会错：
//      把第10章原题的 main 交互循环直接搬进了函数里，
//      没有意识到这一题的语义是「从给定字符串求值」，
//      不是「从 stdin 读」。

// ❌ bug 3：evaluate_RPN_expression 全程 scanf 从 stdin 读，
//    expression 参数从头到尾没碰过。
//    这说明函数的语义与题目的语义不一致。
//    你为什么会错：
//      原第10章编程题6 是「交互式」，边读边算；
//      本题是「批量式」，先读入一行表达式字符串，再交给函数。
//      这是「交互式 → 字符串解析式」的转换，不能照搬原题。

// ❌ bug 4：数字判断 `ch >= '1' && ch <= '9'` 漏了 '0'。
//    RPN 操作数是个位整数 0~9，不是 1~9。
//    输入 "0 =" 时 '0' 会走到 else 分支 exit(-1)。
//    应改为 ch >= '0' && ch <= '9'。

// ⚠️ bug 5：ch 用 char 接 scanf("%c", &ch) 的返回值，
//    与 EOF 处理配合不严谨。scanf 判返回值 == 1 能跑，
//    但和 EOF 配合时 ch 的行为不够规范，用 int 更稳。

// ⚠️ 拼写：expreddion → expression。

// ============================================================
// * 修正版（本文件唯一可编译的 main）
// * 保留你的栈结构、函数划分、注释风格，只改必要的地方。
// ============================================================

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define STACK_SIZE  100

// 修正 1：stack 用 int 存，中间结果不会被截断。
int stack[STACK_SIZE];
int top = 0;

int evaluate_RPN_expression(const char *expression);

void make_empty(void)
{
    top = 0;
}

bool is_empty(void)
{
    return top == 0;
}

bool is_full(void)
{
    return top == STACK_SIZE;
}

void stack_overflow(void)
{
    printf("Expression is too complex\n");
    exit(EXIT_FAILURE);
}

void stack_underflow(void)
{
    printf("Not enough operands in expression\n");
    exit(EXIT_FAILURE);
}

void push(int value)
{
    if (is_full()) stack_overflow();
    stack[top++] = value;
}

int pop(void)
{
    if (is_empty()) stack_underflow();
    return stack[--top];
}

int main(void)
{
    char expr[100];   // 读入的一整行 RPN 表达式

    for (;;) {
        // 拼写：expreddion → expression
        printf("Enter an RPN expression: ");

        // 修正 2：用 fgets 读一整行表达式（含空格），不含末尾换行。
        // 原代码把 stack 传给函数，参数不对；这里应传表达式字符串。
        if (fgets(expr, sizeof(expr), stdin) == NULL)
            break;

        int sum = evaluate_RPN_expression(expr);
        printf("Value of expression: %d\n", sum);
    }

    return 0;
}

// 修正 3：函数从 expression 字符串解析，不再 scanf 从 stdin 读。
// 修正 4：数字判断改为 '0'~'9'。
int evaluate_RPN_expression(const char *expression)
{
    make_empty();

    // 遍历 expression 字符串，直到 '\0' 或 '='。
    // 空格和其他非操作数非运算符字符直接跳过。
    while (*expression != '\0' && *expression != '=') {
        if (*expression >= '0' && *expression <= '9') {
            // 数字：压栈
            push(*expression - '0');
        }
        else if (*expression == '+' || *expression == '-' ||
                 *expression == '*' || *expression == '/') {
            // 运算符：弹出两个操作数，计算，压回结果
            int right = pop();
            int left = pop();
            int result;
            switch (*expression) {
                case '+': result = left + right; break;
                case '-': result = left - right; break;
                case '*': result = left * right; break;
                case '/': result = left / right; break;
            }
            push(result);
        }
        // 空格等其他字符直接跳过
        expression++;
    }

    // '=' 或 '\0' 结束，栈顶即结果
    return pop();
}

// ============================================================
// * 对你原来注释的点评（保留下来是有价值的）
// ============================================================
// 1. 「我们用死循环，将关键代码转移至外部函数，这时结束就在他身上」
//    ✅ 思路对：把核心逻辑抽到函数，main 只负责循环调用。
//    但这次的「结束条件」其实在函数内部（遇到 '=' 就返回），
//    main 的 for(;;) 只是「一直等用户输入新表达式」，
//    不是函数内部的结束条件。
//
// 2. 「因为是循环调用，每次清空栈。(其实只要对的上，栈每次都会清空)」
//    ✅ 分析到位：
//       - 正常情况：遇到 '=' 时 pop 掉最后结果，栈空；
//       - 异常情况：栈上溢/下溢会 exit，不会回到下一轮。
//    所以「每次清空栈」是防御性的好习惯，即使前一轮「理论上」已经空。
//
// 3. 「scanf 跳过空白符」
//    ✅ 正确：scanf(" %c", &ch) 里 %c 前的空格会跳过前导空白。
//    这个特性在交互式版本很有用；改成字符串解析后，
//    就由「遍历字符串 + 手动跳空格」代替了。
//
// 4. 「我们排除了 EOF 这个必须退出的还有一个应该退出返回的 '='，
//    注意后续用判断区别对待」
//    ✅ 思路清晰：EOF 和 '=' 都要退出循环，
//    但前者应该「异常退出」，后者「正常返回」。
//    修正版里「遇到 '\0' 或 '=' 退出」正是这个思路的等价形式：
//    字符串模式下 '\0' 相当于交互模式的 EOF（输入结束）。
//
// 5. 「进来的如果不是要的，直接推出了」
//    ✅ 原题假设输入合法，可以不用 default。
//    修正版简化成「空格和其他字符直接跳过」，因为表达式字符串里
//    非操作数非运算符的字符本来只有空格，
//    在遍历中遇到就跳过，不会误判为「非法输入」。
//
// ============================================================
// * 关键设计思路差异
// ============================================================
// 原第10章编程题6 是「交互式」的：
//   每次 scanf("%c") 读一个字符，读一个就处理一个。
//   输入和计算是「交错」进行的。
//
// 现在第13章编程题14 是「批量」的：
//   先把整行 RPN 表达式读成一个字符串，
//   再把字符串交给函数，函数内部用指针遍历字符串。
//   输入和计算是「分离」的。
//
// 这是「交互式 → 字符串解析式」的转换，
// 不能直接照搬原题代码，必须重写读取方式。
// 你的代码把 scanf 搬进函数里，这正是「没意识到转换」的表现。
//
// ============================================================
// * 验证
// ============================================================
// 输入 "1 2 3 * + ="
//   evaluate_RPN_expression 遍历字符串：
//     '1' → push(1) → stack=[1]
//     '2' → push(2) → stack=[1,2]
//     '3' → push(3) → stack=[1,2,3]
//     '*' → pop()=3, pop()=2, 2*3=6 → push(6) → stack=[1,6]
//     '+' → pop()=6, pop()=1, 1+6=7 → push(7) → stack=[7]
//     '=' → 退出循环
//     return pop() = 7  ✅
//
// 输入 "5 8 * 4 9 - / ="
//   5,8,* → 40 压栈
//   4,9,- → -5 压栈
//   /     → 40 / -5 = -8 压栈
//   =     → return -8  ✅
//
// 输入 "9 9 * 9 * ="
//   9*9 = 81 压栈（int，无溢出）
//   81*9 = 729 压栈（int，无溢出）
//   = → return 729  ✅
//   原代码这里返回 -39，栈用 char 的 bug 被修掉了
//
// 输入 "0 ="
//   数字判断改成 '0'~'9'，0 能进栈
//   = → return 0  ✅
//   原代码 '0' 不在 '1'~'9' 里，会 exit(-1)
//
// ============================================================
// 批改总结
// ============================================================
// ❌ bug 1：char stack[] → int stack[]。
//    中间结果可能超出 char 范围，如 9*9*9 = 729 溢出。
//    你为什么会错：只看了「操作数是个位数」，忘了「中间结果是任意 int」。
// ❌ bug 2：main 传 stack 给函数，无意义；参数应为 RPN 表达式字符串。
// ❌ bug 3：evaluate_RPN_expression 没用 expression 参数，
//    全程 scanf 从 stdin 读，不符合「从字符串解析」的语义。
//    你为什么会错：把原题（交互式）搬进函数里，没意识到这是转换。
// ❌ bug 4：数字判断漏了 '0'，改为 '0'~'9'。
// ⚠️ bug 5：ch 用 char，与 EOF 处理不严谨，改 int 更好。
// ⚠️ 拼写：expreddion → expression。
//
// 你的注释整体理解到位：
//    - 死循环 + 函数抽取的架构理解正确；
//    - 「每次清空栈」的防御性分析到位；
//    - 「EOF 和 '=' 区分退出」的思路清晰；
//    - 「非预期输入 exit」的简化思路在字符串模式下变成了「跳过」。
//
// ✅ 修正版：
//    - stack 用 int；
//    - evaluate_RPN_expression 遍历 expression 字符串；
//    - main 用 fgets 读一行表达式，传给函数。
// ============================================================