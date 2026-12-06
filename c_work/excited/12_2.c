// ============================================================
// 12.2节 第3、4题
// ============================================================

// ------------------------------------------------------------
// * 第3题：用双指针反转数组
// ------------------------------------------------------------

// * 你的原答：
// 3.答: {10, 9, 8, 7, 6, 5, 4, 3, 2, 1}

// * 批改：✅ 完全正确。
// 过程：
//   p 指向 a[0]，q 指向 a[9]。
//   交换 *p 和 *q，然后 p++、q--，向中间靠拢。
//   p < q 不再成立时结束，数组正好反转。
//   a[0]↔a[9]，a[1]↔a[8]，a[2]↔a[7]，a[3]↔a[6]，a[4]↔a[5]。
//   结果：{10, 9, 8, 7, 6, 5, 4, 3, 2, 1}
//
// ? 小补充：
//   `*p++ = *q;` 等价于 `*(p++) = *q;`，
//   先取 *p 作为左值，再 p 自增，不是先自增再解引用。
//   `*q-- = temp;` 同理。
//   这两行是本题最容易看错的写法，但你没有掉坑。

// ------------------------------------------------------------
// * 第4题：用 top_ptr 重写 make_empty、is_empty、is_full
// ------------------------------------------------------------

// * 你的原答：
/*
#include <stdbool.h>
#define STACK_SIZE 100
int contents[STACK_SIZE];
int *top_ptr = contents;
void make_empty(void)
{
    top_ptr = &contents[0];
}
bool is_empty(void)
{
    return top_ptr == &contents[0];
}
bool is_full(void)
{
    return top_ptr == contents + STACK_SIZE;
}
void push(int i)
{
    if (is_full())
        stack_overflow();
    else
        contents[*top_ptr++] = i;
}
int pop(void)
{
    if (is_empty())
        stack_underflow();
    else
        return contents[*--top_ptr];
}
*/

// * 批改：
//
// ✅ make_empty：
//    top_ptr = &contents[0];
//    把 top_ptr 重置到栈底，正确。
//
// ✅ is_empty：
//    return top_ptr == &contents[0];
//    top_ptr 指向栈底表示空，正确。
//
// ✅ is_full：
//    return top_ptr == contents + STACK_SIZE;
//    top_ptr 指向栈顶之后一个位置表示满，正确。
//    contents + STACK_SIZE 等价于 &contents[STACK_SIZE]。
//
// ❌ push 错误：
//    contents[*top_ptr++] = i;
//    这不是“把 i 写到栈顶然后 top_ptr 自增”。
//    实际执行顺序：
//      1. *top_ptr++  先取 *top_ptr（也就是 contents[0] 的值），
//         再让 top_ptr 自增；
//      2. 拿这个值当下标，写 contents[那个值] = i。
//    结果是把 i 写到了 contents[contents[0]] 的位置，完全错了。
//
//    正确写法：
//      *top_ptr++ = i;
//    先解引用 top_ptr 作为左值，写入 i，然后 top_ptr 自增。
//
// ❌ pop 错误：
//    return contents[*--top_ptr];
//    同样多了一层解引用。
//    实际执行：
//      1. *--top_ptr  先自减 top_ptr，再解引用，得到栈顶元素的值；
//      2. 拿这个值当下标，返回 contents[那个值]。
//    返回的是“栈顶元素值作为下标”的那个元素，完全错了。
//
//    正确写法：
//      return *--top_ptr;
//    先自减 top_ptr，再解引用，返回栈顶元素。
//
// ------------------------------------------------------------
// * 关于“contents[*top_ptr++]”和“*top_ptr++”的区别，这是本题的关键：
// ------------------------------------------------------------
// *top_ptr++ = i;
//   等价于 *(top_ptr++) = i;
//   先解引用（得到 contents[top] 这个左值），写入 i，
//   然后 top_ptr 自增。这是栈 push 的标准写法。
//
// contents[*top_ptr++] = i;
//   先算 *top_ptr++，得到一个 int 值（当前栈顶元素的值），
//   再拿它当数组下标，写到 contents[那个值]。
//   语义完全变了，不是 push。
//
// * 同理，pop 写 *--top_ptr：
//   先自减 top_ptr，再解引用，取栈顶元素。
//   你写成 contents[*--top_ptr]，就变成“取栈顶元素的值当数组下标，
//   再取 contents[那个下标]”，不是 pop。
//
// ------------------------------------------------------------
// * 修正版（只改 push 和 pop 两行）：
// ------------------------------------------------------------

#include <stdbool.h>

#define STACK_SIZE 100

int contents[STACK_SIZE];
int *top_ptr = contents;

void make_empty(void)
{
    top_ptr = &contents[0];
}

bool is_empty(void)
{
    return top_ptr == &contents[0];
}

bool is_full(void)
{
    return top_ptr == contents + STACK_SIZE;
}

void push(int i)
{
    if (is_full())
        stack_overflow();
    else
        *top_ptr++ = i;      // 修正：去掉 contents[...]，直接解引用 top_ptr 作为左值。
}

int pop(void)
{
    if (is_empty())
        stack_underflow();
    else
        return *--top_ptr;   // 修正：去掉 contents[...]，直接返回 --top_ptr 解引用。
}

// * 验证：
//   make_empty 后 top_ptr == &contents[0]，is_empty 为真。
//   push(5)：*top_ptr++ = 5 写入 contents[0]，top_ptr 指向 contents[1]。
//   push(7)：*top_ptr++ = 7 写入 contents[1]，top_ptr 指向 contents[2]。
//   pop()：*--top_ptr 先自减到 contents[1]，返回 7。
//   pop()：*--top_ptr 先自减到 contents[0]，返回 5。
//   top_ptr 回到 &contents[0]，is_empty 为真。
//   全部正确。

// ============================================================
// 批改总结：
// ============================================================
// 第3题：✅ 完全正确，数组反转结果正确。
//         *p++ 和 *q-- 的求值顺序你也理解对了。
//
// 第4题：
// ✅ make_empty：正确。
// ✅ is_empty：正确。
// ✅ is_full：正确。
// ❌ push：写成 contents[*top_ptr++] = i，多了一层解引用。
//         应改为 *top_ptr++ = i;
// ❌ pop： 写成 return contents[*--top_ptr]，多了一层解引用。
//         应改为 return *--top_ptr;
//
// 关键区分：
//   *top_ptr++ = i;     先解引用写入，再自增 → 正确的 push
//   contents[*top_ptr++] = i;  先取栈顶元素的值当数组下标 → 错误
//   *--top_ptr           先自减，再解引用 → 正确的 pop
//   contents[*--top_ptr] 先取栈顶元素的值当数组下标 → 错误
//
// * C23 变化：
//   指针算术、自增自减、解引用的规则与 C99/C11 一致，
//   本题没有 C23 特有变化。
// ============================================================