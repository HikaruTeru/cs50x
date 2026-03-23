# 初始化一个集合对象。在 Python 中，set 的底层实现是哈希表。
# 它保证了成员检查（in 操作）的时间复杂度平均为 O(1)
# 创建一个变量words来存储所有的word；然后将其赋值给一个字典（python简称为dict）——获得哈希表
words = set()

# 把一个词作为输入参数，如果词在字典中则返回 True ，否则返回 False
def check(word):
    # word.lower() 将输入的单词统一转为小写，确保检查不区分大小写
    # 'in' 关键字触发集合的哈希查找逻辑
    if word.lower() in words:   
        return True
    else:
        return False
    # 在 Python 中，上述逻辑可以简写为一行：return word.lower() in words

# 接受一个字符串参数作为字典文件的名称
# 将字典加载到内存中，如果成功加载返回 True ，否则返回 False
def load(dictionary):
    file = open(dictionary, "r")  # 使用内置 open 函数以只读模式 ("r") 打开指定的字典文件
                                  # file 是一个文件对象，也是一个可迭代对象
    # 遍历文件对象，Python 会逐行读取，效率很高
    for line in file:
        word = line.rstrip()    # rstrip() 函数用于移除字符串末尾的空白字符（主要是换行符 \n）
        words.add(word)      # 将处理后的单词添加到集合 words 中，Python 内部会自动处理哈希计算和冲突解决。
    file.close()    # 关闭文件流，释放系统资源（类似于 C 中的 fclose）
    return True     # 逻辑执行完毕，返回加载成功

# 获取当前内存中存储的对象数量
# 不接受任何参数，但最终将返回字典的大小
# 如果字典已加载则返回单词数，否则返回0
def size():
    # len() 是 Python 的内置函数，对于集合对象，它直接读取对象头部的 size 属性
    # 时间复杂度为 O(1)，不需要像 C 语言有时需要手动计数或遍历
    return len(words)

# 释放内存，将其归还给计算机
def unload():   
    # 从内存中卸载字典，如果成功则返回true，否则返回false
    # Python 拥有垃圾回收机制，当程序结束或变量不再被引用时，内存会自动释放。
    # 这里的函数只是为了兼容原有的 API 结构。
    return True