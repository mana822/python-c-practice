// ============================================================
// 第11章 第2题：用 find_closest_flight 函数选择航班
// 题目原型：
//   void find_closest_flight(int desired_time, int *departure_time,
//                            int *arrival_time);
// 航班表：
//   8:00  → 10:16  = 480  → 616
//   9:43  → 11:52  = 583  → 712
//   11:19 → 13:31  = 679  → 811
//   12:47 → 15:00  = 767  → 900
//   14:00 → 16:08  = 840  → 968
//   15:45 → 17:55  = 945  → 1075
//   19:00 → 21:20  = 1140 → 1280
//   21:45 → 23:58  = 1305 → 1438
// ============================================================

// * 你的代码（保留原样，在原处标注）：
#include <stdio.h>

void find_closest_flight(int desired_time, int *departure_time, int *arrival_time);

int main(void)
{
    int desired_time, departure_time, arrival_time;

    printf("What desired_time? ");
    scanf("%d", &desired_time);

    // ✅ 传地址，函数通过指针写回两个结果，符合题目要求。
    find_closest_flight(desired_time, &departure_time, &arrival_time);

    printf("Departure_time: %d\n", departure_time);
    printf("Arrival_time: %d\n", arrival_time);

    return 0;
}
/*
void find_closest_flight(int desired_time, int *departure_time, int *arrival_time)
{
    / ✅ 分档逻辑正确：找第一个 >= desired_time 的航班，
    /    也就是“能赶上的下一班”，与第5章第8题的语义一致。
    / ✅ 逗号表达式同时给两个指针赋值，合法。

    if (desired_time <= 480)
        *departure_time = 480, *arrival_time = 616;       // 8:00 → 10:16  ✅

    else if (desired_time <= 583)
        *departure_time = 583, *arrival_time = 712;       // 9:43 → 11:52  ✅

    else if (desired_time <= 679)
        *departure_time = 679, *arrival_time = 811;       // 11:19 → 13:31 ✅

    else if (desired_time <= 767)
        *departure_time = 767, *arrival_time = 900;       // 12:47 → 15:00 ✅

    else if (desired_time <= 840)
        *departure_time = 840, *arrival_time = 968;       // 14:00 → 16:08 ✅

    else if (desired_time <= 945)
        *departure_time = 945, *arrival_time = 1075;      // 15:45 → 17:55 ✅

    else if (desired_time <= 1140)
        *departure_time = 1140, *arrival_time = 1280;     // 19:00 → 21:20 ✅

    else
        / ❌ 错误：起飞时间写成了 1350，应为 1305。
        /    21:45 = 21*60 + 45 = 1260 + 45 = 1305；
        /    1350 = 22*60 + 30 = 22:30，不是 21:45。
        *departure_time = 1350, *arrival_time = 1438;     // 应为 1305 → 1438

    return;
}
*/
// ============================================================
// * 批改：
// ============================================================
// ✅ 函数原型、main 调用、传地址、写回结果，全部符合题目要求。
// ✅ 分档逻辑正确：第一个 >= desired_time 的航班。
// ✅ 前 7 档的起飞和抵达分钟数全部正确。
// ✅ 逗号表达式同时给两个指针赋值，合法。
//
// ❌ 唯一错误：最后一档起飞时间 1305 写成了 1350。
//    21:45 = 1305，不是 1350。
//    1350 对应 22:30，航班表里没有这个时间。
//
// * 修正：把 1350 改成 1305。
// ============================================================
// * 修正版（只改一个数字）：
// ============================================================

void find_closest_flight(int desired_time, int *departure_time, int *arrival_time)
{
    if (desired_time <= 480)
        *departure_time = 480, *arrival_time = 616;
    else if (desired_time <= 583)
        *departure_time = 583, *arrival_time = 712;
    else if (desired_time <= 679)
        *departure_time = 679, *arrival_time = 811;
    else if (desired_time <= 767)
        *departure_time = 767, *arrival_time = 900;
    else if (desired_time <= 840)
        *departure_time = 840, *arrival_time = 968;
    else if (desired_time <= 945)
        *departure_time = 945, *arrival_time = 1075;
    else if (desired_time <= 1140)
        *departure_time = 1140, *arrival_time = 1280;
    else
        *departure_time = 1305, *arrival_time = 1438;   // 修正：1350 → 1305
}

// ============================================================
// * 验证：
// ============================================================
// 输入 60（1:00）：
//   60 <= 480 → departure=480, arrival=616
//   8:00 → 10:16  ✅
//
// 输入 510（8:30）：
//   510 > 480, 510 <= 583 → departure=583, arrival=712
//   9:43 → 11:52  ✅
//
// 输入 1300（21:40）：
//   1300 > 1140 → departure=1305, arrival=1438
//   21:45 → 23:58  ✅
//
// 输入 1400（23:20）：
//   1400 > 1140 → departure=1305, arrival=1438
//   超过最后一班，仍选最后一班  ✅（与第5章第8题语义一致）
//
// ============================================================
// * 批改总结：
// ============================================================
// ✅ 函数原型、main 调用、分档逻辑、指针写回，全部正确。
// ✅ 前 7 档起飞/抵达分钟数全部正确。
// ❌ 最后一档起飞时间 1350 应为 1305。
//    21:45 = 21*60+45 = 1305，不是 1350。
// * 只改一个数字即可。
//
// ? C23 变化：函数参数值传递、指针规则与 C99/C11 一致，
//   本题没有 C23 特有变化。
// ============================================================