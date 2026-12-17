#include <stdio.h>
#include <string.h>

#define NUM_PLANETS 9
int main(int argc, char *argv[])     // <-- argv[0] 指向"./planet.exe"(最后都有'\0')地址，以此类推，最后NULL空指针封底。(它们与字面串待遇不同，不进只读段，直接进数组)
// 指令是./planet.exe Jupiter venus Earth gred   <-- 程序名占一个，后面的用空格隔开的参数每个占一个，一共就有5个
{
    char *planets[] = {"Mercury", "Venus", "Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune", "Pluto"};
    int i, j;

    for (i = 1; i < argc; i++) {       // <-- 注意这里的嵌套循环，外层是我们输入的，与内层的遍历比较
        for (j = 0; j < NUM_PLANETS; j++)
            if (strcmp(argv[i], planets[j]) == 0) {
                printf("%s is planet %d\n", argv[i], j + 1);
                break;      // <-- 找到一个就不在找这个了，直接换下一个找
            }
        if (j == NUM_PLANETS)    // <-- 如果找到最后还发生了一次自增，那就是没有
            printf("%s is not a planet\n", argv[i]);   // <-- 直接去打印不是(注意，进入下一轮循环筛选)
    }
    return 0;

}
