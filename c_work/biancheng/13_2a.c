// ============================================================
// 第13章 第2题：改进 remind.c 程序
// 题目：
//   (a) 日期为负数或大于 31，显示出错消息，并忽略提醒。用 continue。
//   (b) 允许用户输入日期、24 小时格式的时间和提醒。
//       提醒列表按日期排序，再按时间排序。
//   (c) 程序显示一年的提醒列表。用户按 月/日 格式输入日期。
// ============================================================

// ============================================================
// * 你的代码（保留原样，改动处直接标注）
// ============================================================

#include <stdio.h>
#include <string.h>

#define MAX_REMIND 50    /* 提醒事项的最大长度 */
#define MSG_LEN 60       /* 提醒消息的最大长度 */

int read_line(char str[], int n);

int main(void)
{
    // 修改 1：列宽从 MSG_LEN+3 改为 MSG_LEN+10。
    // 原版 reminders[MAX_REMIND][MSG_LEN+3]：
    //   最坏情况：month(2) + '/' + day(2) + '/' + hour(2) + msg(60) = 68 字符，
    //   加 '\0' 是 69 字节，MSG_LEN+3 = 63 装不下，越界。
    //   你为什么会漏：只算了 msg 的长度，忘了前面还要拼月/日/时和两个 '/'。
    // 新列宽 MSG_LEN+10 = 70 字节，够用。
    char reminders[MAX_REMIND][MSG_LEN+10];

    // 修改 2：day_str 从 [3] 改为 [4]。
    // 原版 char day_str[3]：
    //   sprintf(day_str, "%2d", 15) 写 "15\0"，3 字节；
    //   再 strcat(day_str, "/") 覆盖 '\0' 变 "15/\0"，4 字节；
    //   day_str[3] 装不下，越界。
    //   month_str[4] 够用（"12/" + '\0' = 4），hour_str[4] 够用（"23" + '\0' = 3）。
    //   你为什么会漏：%2d 是 2 位，加上 '/' 和 '\0' 实际是 4 字节，
    //   只看"两位数字"就拍脑袋写了 3。
    char day_str[4], msg_str[MSG_LEN+1], month_str[4], hour_str[4];

    int day_num[MAX_REMIND], month_num[MAX_REMIND], hour_num[MAX_REMIND];
    int day, month, hour, i, j, num_remind = 0;

    for (;;) {
        if (num_remind == MAX_REMIND) {
            printf("-- No space left --\n");
            break;
        }

        printf("Enter month/day/hour and reminder: ");

        // 修改 3（补充）：检查 scanf 返回值。
        // 原版 scanf("%2d/%2d/%2d", &month, &day, &hour); 没检查。
        // 如果输入格式错（比如输入 "abc"），scanf 返回 0，
        // month/day/hour 保持上一次的值，可能导致误插入或死循环。
        // 补充：返回值 != 3 就退出，避免用旧值。
        if (scanf("%2d/%2d/%2d", &month, &day, &hour) != 3)
            break;

        if (month == 0) break;

        // 修改 4（补充）：把日期检查提前到 sprintf 之前，并加错误消息。
        // 原版有两处不妥：
        //   1. 检查放在 sprintf 之后，白白 sprintf 了一份无用的 day_str；
        //   2. 只有 continue，没有显示出错消息，不符合题目 (a) 的要求。
        //   3. day < 0 按题目原文只查负数，但日期 0 实际也无效，
        //      改成 day < 1 更合理；month 也补个范围检查。
        // 补充后：
        if (month < 1 || month > 12 || day < 1 || day > 31) {
            printf("Invalid date; ignored.\n");
            read_line(msg_str, MSG_LEN);   // 仍要读掉这一行剩余部分
            continue;
        }

        // 检查通过后再做赋值和 sprintf
        day_num[num_remind] = day;
        month_num[num_remind] = month;
        hour_num[num_remind] = hour;

        sprintf(month_str, "%2d", month);
        strcat(month_str, "/");
        sprintf(day_str, "%2d", day);
        strcat(day_str, "/");
        sprintf(hour_str, "%2d", hour);

        read_line(msg_str, MSG_LEN);

        // 按 month -> day -> hour 顺序找插入位置，排序逻辑不变
        for (i = 0; i < num_remind; i++)
            if (month < month_num[i]) break;
            else if (month == month_num[i])
                if (day < day_num[i]) break;
                else if (day == day_num[i])
                    if (hour < hour_num[i]) break;

        for (j = num_remind; j > i; j--) {
            strcpy(reminders[j], reminders[j-1]);
            month_num[j] = month_num[j-1];  // 三个数组同步
            day_num[j] = day_num[j-1];
            hour_num[j] = hour_num[j-1];
        }

        strcpy(reminders[i], month_str);
        strcat(reminders[i], day_str);
        strcat(reminders[i], hour_str);
        strcat(reminders[i], msg_str);

        num_remind++;
    }

    printf("\nYear Reminder\n");
    for (i = 0; i < num_remind; i++)
        printf(" %s\n", reminders[i]);

    return 0;
}

int read_line(char str[], int n)
{
    int ch, i = 0;
    while ((ch = getchar()) != EOF && ch != '\n')
        if (i < n)
            str[i++] = ch;
    str[i] = '\0';
    return i;
}

// ============================================================
// * 批改
// ============================================================
// ✅ 整体思路正确：
//   - 三条题目要求都实现：日期检查、时间参与排序、一年提醒列表。
//   - 排序逻辑：month 优先，然后 day，然后 hour，正确。
//   - 三个数组 month_num/day_num/hour_num 同步移位，正确。
//   - read_line 正确读掉剩余行，scanf 后不会残留垃圾。
//   - 输入 month == 0 退出，正确。
//   - 满 MAX_REMIND 时退出，正确。
//
// ❌ 错误 1：reminders 列宽 MSG_LEN+3 不够。
//    最坏情况 68 字符 + '\0' = 69 字节，MSG_LEN+3 = 63 装不下，越界。
//    你为什么会漏：只算了 msg 的长度，没算前面 month/day/hour 和两个 '/'。
//    改为 MSG_LEN+10。
//
// ❌ 错误 2：day_str[3] 装不下 "15/" + '\0' = 4 字节。
//    %2d 是 2 位，加 '/' 和 '\0' 是 4 字节。
//    你为什么会漏：只看"两位数字"就写了 3，忘了 '/' 和 '\0'。
//    改为 day_str[4]。month_str[4] 和 hour_str[4] 本来就够。
//
// ❌ 错误 3：日期检查位置不对，且没显示出错消息。
//    原版在 sprintf 之后检查，且只 continue，没有消息。
//    不符合题目 (a)“显示出错消息，并忽略提醒”的要求。
//    已改为：检查提前到 sprintf 之前，并加 printf("Invalid date; ignored.\n")。
//    另外 day < 0 改为 day < 1，因为日期 0 也无效；
//    也顺手补了 month 范围检查（题目没要求，但实际需要）。
//    read_line 仍要调用，否则剩余输入会干扰下一次 scanf。
//
// ⚠️ 警告：scanf 返回值没检查。
//    如果用户输入格式错（如 "abc"），scanf 返回 0，
//    month/day/hour 保持上一次的值，可能误插入或死循环。
//    已补充：if (scanf(...) != 3) break;。
//
// ⚠️ 小提醒：排序时，如果 month/day/hour 全部相等，
//    你的 for 不会 break，i 一直走到 num_remind，
//    然后新条目插到末尾，正确。
// ============================================================