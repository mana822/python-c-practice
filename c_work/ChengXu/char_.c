#include <stdio.h>

int main() {
    // 1. 定义一个 4 字节的 int 变量（十六进制容易看字节）
    int i = 0x11223344; 
    
    // 2. 拿到它的地址，并伪装成一级 char 指针（步长变成 1 字节）
    char *p = (char *)&i; 

    printf("修改前，i 的值: 0x%x\n", i);

    // 3. 核心操作：只修改最低位那个字节（第 0 个字节）
    *(p + 0) = 0xAA; 
    printf("改了第0字节后，i 的值: 0x%x\n", i);

    // 4. 再修改最高位的那个字节（第 3 个字节）
    *(p + 3) = 0xBB; 
    printf("改了第3字节后，i 的值: 0x%x\n", i);

    // 5. 如果我们看内存的物理长相呢？
    printf("\n内存物理长相（从低地址到高地址）:\n");
    for(int j = 0; j < 4; j++) {
        printf("地址 %p : 0x%02x\n", (p + j), *(p + j));
    }

    return 0;
}