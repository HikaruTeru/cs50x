#include <stdio.h>
#include <stdlib.h>

// 接收一个字符串prompt（提示词），输出一个int
int get_int(char *prompt)
{   
    int n;
    printf("%s",prompt);

    // &n 表示获取变量 n 的内存地址，让scanf把结果填进去
    scanf("%d",&n); //读取用户输入的一整行字符串，再尝试把字符串转换成整数

    return n;
}

int main(void)
{
    int i = get_int("Int: ");
    printf("%d",i);
}