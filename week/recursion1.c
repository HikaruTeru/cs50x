#include <stdio.h>
#include <stdlib.h>

int get_int(char *prompt)
{   
    int integer;
    printf("%s",prompt);

    // &n 表示获取变量 n 的内存地址，让scanf把结果填进去
    scanf("%d",&integer); //读取用户输入的一整行字符串，再尝试把字符串转换成整数

    return integer;
}

void draw(int n);

int main(void)
{
    int height = get_int("Height: ");
    draw(height);
}

void draw(int n)
{
    if (n <= 0)
    {
        return;
    }
    else
    {
        for(int i = 0;i < n;i++)
        {
            printf("#");
        }
        printf("\n");
        draw(n-1);
    }
}