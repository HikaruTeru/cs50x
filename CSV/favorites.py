import csv

# step 1：打开文件，使可以访问其中的字节
with open("favorites.csv","r") as file:
   
    # step 2：使用csv.reader告诉名为CSV的Python包
    # 对file做一些有用的事情：开始分析逗号，并允许进一步解析它
    reader = csv.reader(file) 

    # 跳过标题行
    next(reader)

    # 遍历 CSV 文件，打印 each favorite
    # step 3：对文件（或者说reader）中的每一行，打印 row[1]（即行的第二个元素）
    for row in reader:  # “给我文件的第一行、第二行…”
        print(row[1])   # 在这个循环的每次迭代中，row 将包含当前行的所有数据



import csv

with open("favorites.csv","r") as file:
    reader = csv.DictReader(file)
    for row in reader:
        favorite = row["language"]
        print(favorite)



        