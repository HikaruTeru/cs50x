
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char *get_string(const char *prompt);

int main(void)
{
    // 调用 fopen 函数打开名为 "phonebook.csv" 的文件
    // "a" 代表 append 模式：若文件不存在则创建；若存在，文件位置指针将定位至文件末尾进行追加写入
    // 返回一个指向 FILE 结构体的指针，作为后续操作该文件的句柄
    FILE *file = fopen("phonebook.csv", "a");

    // Get name and number
    char *name = get_string("Name: ");
    char *number = get_string("Number: ");

    // Print to file
    fprintf(file, "%s,%s\n", name, number);

    // Close file
    fclose(file);
}

char *get_string(const char *prompt)
{
    printf("%s",prompt);

    char *buffer = malloc(100 * sizeof(char));
    if (buffer == NULL) return NULL;

    scanf("%99s",buffer);
    return buffer;

    free(buffer);
}