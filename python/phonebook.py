import csv

name = input("Name: ")
number = input("Number: ")

with open("phonebook.csv","a",newline = "") as file:
    # 创建一个字典写入器（DictWriter）对象
    # “我的表格有两列，名字分别叫 name 和 number ”
    writer = csv.DictWriter(file,fieldnames = ["name","number"])

    # 映射式写入：传入一个字典，执行写入的动作
    # 字典里的 "name" 对应 fieldnames 里的 "name"
    # 字典里的 "number" 对应 fieldnames 里的 "number"
    writer.writerow({"name":name,"number":number})



