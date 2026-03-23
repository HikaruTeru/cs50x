#include <stdio.h>
#include <stdbool.h>

void bubbleSort(int arr[], int n) {
    int i, j, temp;
    bool swapped;

    for (i = 0; i < n - 1; i++) {
        swapped = false; // 每一轮开始前，重置标记
        
        // 最后 i 个元素已经排好了，不需要再比较
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // 交换元素
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                
                swapped = true; // 发生了交换，说明序列还没排好
            }
        }

        // 如果这一轮没有发生任何交换，说明数组已经有序，提前退出
        if (swapped == false) {
            break;
        }
    }
}

// 打印数组的辅助函数
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int data[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(data) / sizeof(data[0]);
    
    printf("原始数组: \n");
    printArray(data, n);
    
    bubbleSort(data, n);
    
    printf("排序后的数组: \n");
    printArray(data, n);
    return 0;
}