#include <stdio.h>
#include <stdlib.h>

char *get_string(const char *prompt) //prompt是形参提示语,只读的字符串常量
{
    char *buffer = malloc(100 * sizeof(char)); //申请内存
    if (buffer == NULL) return NULL; //类型匹配：内存分配失败返回 NULL

    //“去 prompt 指向的那个地址，把那里的字印出来。”
    printf("%s",prompt); //是传入函数的提示语，"String: " 只读的字符串常量
    
    //命令 scanf 把用户输入的数据写到buffer
    //“从键盘获取用户输入，把它存进去 buffer 指向的地址。”
    scanf("%s",buffer);
    return buffer;  //负责装载用户输入的文字，并把地址带回 main
}

int main(void)
{
    char *s = get_string("String: ");
    printf("%s",s);
}