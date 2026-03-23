

def half_adder(a, b):
    # a, b 为 0 或 1
    sum_bit = a ^ b    # XOR 逻辑
    carry_bit = a & b  # AND 逻辑
    return sum_bit, carry_bit

# 示例：1 + 1
sum_res, carry_res = half_adder(1, 1)
# 输出: Sum: 0, Carry: 1
print(f"Sum: {sum_res}, Carry: {carry_res}") 


class Register:
    def __init__(self, width=8):
        self.storage = [0] * width
        
    def write(self, data_bits, write_enable):
        if write_enable == 1:
            # 只有允许写入时，才更新内部锁存器的状态
            self.storage = data_bits
            print("Memory Updated.")
        else:
            # 否则锁定状态，忽略输入数据
            print("Write inhibited. Memory preserved.")

# 示例：尝试往 8 位寄存器写入数字 42 (00101010)
reg = Register(8)
reg.write([0,0,1,0,1,0,1,0], write_enable=0) # 无效
reg.write([0,0,1,0,1,0,1,0], write_enable=1) # 成功





# 模拟寄存器状态
registers = {"A": 3, "B": 14}
instruction_register = "10000100" # 1000(ADD) 01(B) 00(A)

def execute_cycle(ir):
    opcode = ir[:4]   # 获取操作码
    reg_src = ir[4:6] # 源寄存器代码 01 -> B
    reg_dst = ir[6:8] # 目标寄存器代码 00 -> A
    
    if opcode == "1000": # ADD 逻辑
        # 控制单元指挥 ALU 
        val_b = registers["B"]
        val_a = registers["A"]
        result = val_a + val_b # ALU 计算
        
        # 结果存回寄存器
        registers["A"] = result
        # 输出: ADD Complete: Register A now holds 17
        print(f"ADD Complete: Register A now holds {registers['A']}")

execute_cycle(instruction_register) 




