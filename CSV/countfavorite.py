import csv  # 导入内置的 csv 模块，用于处理逗号分隔值文件

# 使用 with 语句安全打开 "favorites.csv"文件，模式为 "r"（读取）
# 将打开的文件对象命名为 file；with 块结束时文件会自动关闭
with open("favorites.csv","r") as file:

    # 创建一个字典读取器对象：自动读取 CSV 的第一行（表头）作为字典的键
    reader = csv.DictReader(file)
    # Python 特有的“多重赋值”：同时初始化三个变量，分别用于统计三种语言的票数
    scratch , c ,python = 0,0,0

    # 开始遍历 reader 迭代器：reader 会逐行读取 CSV，跳过表头行。
    # 每一行row都是一个字典，如：{"language": "C", "problem": "Mario", ...}
    for row in reader:
        # 从当前行字典中取出键为 "language" 的值，赋值给变量 favorite
        favorite = row["language"]
        # 开始逻辑判断与计数：
        if favorite == "Scratch":
            scratch += 1
        elif favorite == "C":
            c += 1
        # 注意：这里使用elif是为了确保每行数据只会被计入一种语言，且逻辑更严谨
        elif favorite == "Python":
            python += 1

# 当循环结束后（回到 with 代码块的缩进级别外），打印最终统计结果
# 使用 f-string（格式化字符串）将变量的值插入到字符串中
print(f"Scratch: {scratch}")
print(f"C: {c}")
print(f"Python: {python}")




