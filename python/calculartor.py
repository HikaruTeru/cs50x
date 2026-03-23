
x = int(input("X: "))
y = int(input("X: "))

z = x / y

# 插值（Interpolation）：大括号 {} 将变量 z 的值嵌入字符串
# 格式说明符（Format Specifier）： :.50f 中，冒号后的内容规定了显示方式
# .50 表示保留小数点后 50 位，f 表示以定点浮点数（Fixed-point notation）格式输出
print(f"{z:.50f}")

