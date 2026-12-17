// 调用sprintf函数(22.8节)吧日期转换成字符串格式。他会把输出写到字符串中。会自动加'\0'
#include <stdio.h>
#include <string.h>

#define MAX_REMIND 50    /*提醒事项的最大长度*/
#define MSG_LEN 60       /*提醒消息的最大长度*/

int read_line(char str[], int n);

int main(void)
{
    char reminders[MAX_REMIND][MSG_LEN+3];
    char day_str[3], msg_str[MSG_LEN+1];
    int day, i, j, num_remind = 0;

    for (;;) {
        if (num_remind == MAX_REMIND) {
            printf("-- No space left --\n");
            break;
        }
        printf("Enter day and reminder: ");
        scanf("%2d", &day);   // 只装日期，而且还要转化为字符串
        if (day == 0)
            break;
        sprintf(day_str, "%2d", day);   // <-- 转换，地方，规格，数据
        read_line(msg_str, MSG_LEN);   // 是来装信息的

        for (i = 0; i < num_remind; i++)   // 这两个比较非常关键，因为num_remind就是这一轮的，到他为止就行
            if (strcmp(day_str, reminders[i]) <  0)
                break;      // <-- 一旦发现，直接逮住i(小的就去前面，不要往后赶了)
        for (j = num_remind; j > i; j--)   // 这个比较，是从这个当前的空位置j下手，从他往前挪，i空出来给这一轮的数
            strcpy(reminders[j], reminders[j-1]);   // 这轮的j(对应num_remind[后手自增，为下一轮])本就有位置，现在给i以上的位置向上挪动，因为原来的i前面就是它。

        strcpy(reminders[i], day_str);     // 给i分配给它，给他日期。
        strcat(reminders[i],  msg_str);     // 追加消息

        num_remind++;
    }
    printf("\nDay Reminder\n");
    for (i = 0; i < num_remind; i++)    // 正常遍历打印消息
        printf(" %s\n", reminders[i]);

    return 0;
}
int read_line(char str[], int n)
{
    int  ch, i = 0;

    while ((ch = getchar()) != '\n')
        if (i < n)   // 最后留一个给'\0'
            str[i++] = ch;
    str[i] = '\0';
    return i;
}