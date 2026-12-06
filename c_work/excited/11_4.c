// ============================================================
// 11.4节 第3~7题 批改
// ============================================================

// ------------------------------------------------------------
// * 第3题
// 原函数：
// void avg_sum(double a[], int n, double *avg, double *sum)
// {
//     int i;
//     sum = 0.0;
//     for (i = 0; i < n; i++)
//         sum += a[i];
//     avg = sum / n;
// }
// ------------------------------------------------------------

// * 你的原答：
// 3.答: sum 都要改成 *sum, avg 改为*avg

// * 批改：✅ 完全正确。
// 错误原因：
//   sum 和 avg 是指针，直接写 sum = 0.0 只是改了指针本身，
//   没有改它指向的变量；sum += a[i] 也是指针加法，非法。
//   必须用 *sum、*avg 访问所指对象。
// 正确写法：
void avg_sum(double a[], int n, double *avg, double *sum)
{
    int i;
    *sum = 0.0;
    for (i = 0; i < n; i++)
        *sum += a[i];
    *avg = *sum / n;
}

// ------------------------------------------------------------
// * 第4题
// 编写 swap(int *p, int *q)，交换两个变量的值。
// ------------------------------------------------------------

// * 你的原答（注释中）：
/*
void swap(int *p, int *q)
{
    int a;
    a = *p;
    *p = *q;
    *q = a;
}
*/

// * 批改：✅ 完全正确。
// 用临时变量 a 保存 *p，再交换，标准写法。
// 注意：不能写 int a = *p; *p = *q; *q = a; 也没问题，你分开写也正确。
// 本题保留你的写法即可。

// ------------------------------------------------------------
// * 第5题
// void split_time(long total_sec, int *hr, int *min, int *sec);
// total_sec 是从午夜开始的秒数，函数要算出时、分、秒。
// ------------------------------------------------------------

// ! 你的原答（整段注释，批改见下）：
/*
void split_time(long total_sec, int *hr, int *min, int *sec)
{
    total_sec = *hr * 3600 + *min * 60 + *sec;
}
*/

// * 批改：❌ 完全反了。
// 题目要求：输入 total_sec，输出 *hr、*min、*sec。
// 你写成了：用 *hr、*min、*sec 去计算 total_sec，方向相反。
// 而且 *hr、*min、*sec 在函数内未初始化，直接读取是未定义行为。
// 正确逻辑：
//   *hr  = total_sec / 3600;
//   total_sec %= 3600;
//   *min = total_sec / 60;
//   *sec = total_sec % 60;
// 正确写法：
void split_time(long total_sec, int *hr, int *min, int *sec)
{
    *hr = total_sec / 3600;
    total_sec %= 3600;
    *min = total_sec / 60;
    *sec = total_sec % 60;
}

// ------------------------------------------------------------
// * 第6题
// void find_two_largest(int a[], int n, int *largest, int *second_largest);
// 找最大值和第二大值。
// ------------------------------------------------------------

// * 你的原答（注释中）：
/*
void find_two_largest(int a[], int n, int *largest, int *secongd_largest)
{
    if (a[0] > a[1]) *largest = a[0], *secongd_largest = a[1];
    else *largest = a[1], *secongd_largest = a[0];

    for (int i = 2; i < n; i++) {
        if (a[i] > *largest) {
            *secongd_largest = *largest;
            *largest = a[i];
        }
        else if (a[i] > *secongd_largest) *secongd_largest = a[i];
    }
}
*/

// * 批改：✅ 核心逻辑完全正确。
// 先比较 a[0]、a[1] 初始化 largest 和 second_largest，
// 再从 a[2] 开始遍历，遇到更大就更新，否则检查第二大。
// 唯一问题：变量名拼写错误 secongd_largest → second_largest。
// 另外建议处理 n < 2 的情况，但题目默认 n 足够。
// 修正后：
void find_two_largest(int a[], int n, int *largest, int *second_largest)
{
    if (a[0] > a[1]) {
        *largest = a[0];
        *second_largest = a[1];
    } else {
        *largest = a[1];
        *second_largest = a[0];
    }

    for (int i = 2; i < n; i++) {
        if (a[i] > *largest) {
            *second_largest = *largest;
            *largest = a[i];
        } else if (a[i] > *second_largest) {
            *second_largest = a[i];
        }
    }
}

// ------------------------------------------------------------
// * 第7题
// void split_date(int day_of_year, int year, int *month, int *day);
// day_of_year 是 1~366，求月份和日期。
// ------------------------------------------------------------

// ! 你的原答（整段注释，批改见下）：
/*
void split_date(int day_of_year, int year, int *month, int *day)
{
    if (year % 4 == 0 && year % 100 != 0 || year % 400 == 0) {
        if (day_of_year <= 30) *month = 1, *day = day_of_year;
        else if (day_of_year <= 59) *month = 2, *day = day_of_year - 30;
    }
    // 略！！！！
}
*/

// * 批改：❌ 不完整，且逻辑有错。
// 1. 只写了 1、2 月，后面全缺，函数不完整。
// 2. 闰年判断表达式优先级正确：
//    `year % 4 == 0 && year % 100 != 0 || year % 400 == 0`
//    等价于 `(year%4==0 && year%100!=0) || year%400==0`，
//    但建议加括号，可读性更好。
// 3. 闰年 2 月有 29 天，第 31~60 天是 1 月 31 天 + 2 月 1~29 天。
//    你写 day_of_year <= 59 时 month=2，day=day_of_year-30，
//    这会把 2 月 29 日（第60天）漏掉或算错。
// 4. 正确做法：用每月天数数组，闰年把 2 月改成 29，
//    循环减去每月天数，直到 day_of_year 小于等于当前月天数。
// 正确写法：
void split_date(int day_of_year, int year, int *month, int *day)
{
    // 平年每月天数，下标 1~12 使用，0 占位。
    int days_in_month[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // 闰年 2 月改成 29 天。
    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
        days_in_month[2] = 29;

    *month = 1;
    while (day_of_year > days_in_month[*month]) {
        day_of_year -= days_in_month[*month];    // <-- 每次都减，直到小于，那么就是它的日期
        (*month)++;    // <-- 细节圆括号
    }
    *day = day_of_year;
}

// ============================================================
// 批改总结：
// ============================================================
// 第3题：✅ 完全正确，sum/avg 都要加 *。
// 第4题：✅ 完全正确，swap 用临时变量交换。
// 第5题：❌ 方向反了，应该从 total_sec 算 hr/min/sec，
//         正确逻辑见上面的 split_time。
// 第6题：✅ 核心逻辑正确，变量名拼写改成 second_largest。
// 第7题：❌ 不完整且闰年 2 月处理错误，
//         正确做法用每月天数数组，闰年改 2 月为 29。
// ============================================================