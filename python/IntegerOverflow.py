import time

# C 语言 32 位有符号整数的最大值是 2,147,483,647
C_INT_MAX = 2147483647

n = 1
while True:
    n *= 2
    print(f"当前数值: {n}")
    
    if n > C_INT_MAX:
        print("-" * 30)
        print(f"警报：当前数值已超过 C 语言 32 位整数上限！")
        print(f"此时在 C 语言中，由于『整数溢出』，它可能已经变成了负数或 0 ")
        print(f"但在 Python 中，它依然在增长：{n}")
        print("-" * 30)
        
        # 我们可以让它跑得更远，计算一个 C 语言绝对无法表示的超大数字
        huge_number = n ** 10  # 再次指数级放大
        print(f"Python 甚至可以轻松计算更大的数：\n{huge_number}")
        break

    time.sleep(0.1) # 稍作停顿方便观察


