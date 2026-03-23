

from cs50 import get_int

def main():  # Python 中如果一个函数不需要外部数据，它的括号应该是空的
    height = mario()
    for i in range(height):
        print("#") 
    
# mario()的功能是“获取输入并返回”
# 定义时去掉 n，因为它是在函数内部通过 get_int 产生的
def mario():
    while True:
        n = get_int("Height: ")
        if n > 0:
            return n

main()

