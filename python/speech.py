import pyttsx3

# 对象初始化：调用了库的 init() 工厂函数
# 在内存中创建并初始化一个语音引擎对象（命名为 engine）
# 这个对象就像是一个“虚拟播音员”，负责联系操作系统，准备好声卡驱动和默认语速、音量等参数
engine = pyttsx3.init()
name = input("Name: ")

# 将想要说的字符串加入到一个待办事项队列中
engine.say(f"hello,{name}")
engine.runAndWait() # 运行该语音并等待它完成

