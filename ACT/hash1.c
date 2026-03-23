#include <stdio.h>
#include <ctype.h>  // 包含 toupper 函数，用于大小写转换

// 函数声明
unsigned int hash(const char *word);

int main(void)
{
    // 测试用例：包含大写、小写开头以及相同首字母的单词
    char *names[] = {"Alice", "apple", "Bob", "Zebra", "Query"};
    
    for (int i = 0; i < 5; i++)
    {
        // 获取哈希索引
        unsigned int index = hash(names[i]);
        
        // 打印单词及其对应的 0-25 索引
        printf("Word: %-10s -> Index: %u\n", names[i], index);
    }

    return 0;
}

//哈希函数：将名字按首字母映射到 0-25
//参数：word - 待哈希的字符串
//返回：0 到 25 之间的无符号整数
unsigned int hash(const char *word)
{
    // 1. 获取单词的第一个字符：word[0]
    // 2. 统一转换为大写：toupper()，确保 'a' 和 'A' 映射结果一致
    // 3. 减去基准值 'A'：利用 ASCII 码的连续性
    //    'A' (65) - 'A' (65) = 0
    //    'B' (66) - 'A' (65) = 1
    //    ...
    //    'Z' (90) - 'A' (65) = 25
    return toupper(word[0]) - 'A';
}