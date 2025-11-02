/*
 * CPU仿真器（简化版）
 * =====================================
 * 功能：
 *  - 设计并实现一个简化CPU仿真器
 *  - 支持基本指令集和两种寻址方式
 *  - 能运行累加(1~N)和阶乘(N!)程序
 *
 * 结构：
 *  - 程序计数器 PC
 *  - 寄存器组（R0-R3）
 *  - 累加器 ACC
 *  - 内存 memory
 *  - ALU算术逻辑单元
 *  - 控制信号查表（根据opcode控制执行）
 *
 * 作者：
 * 班级：
 * 学号：
 */

/*
 * CPU仿真器（简化版）- 修复版
 * 修复了条件跳转逻辑和程序流程
 */

/*
 * CPU仿真器 - 符合实验要求版本
 * 支持基础指令集: LOAD, STORE, ADD, SUB, JUMP, HALT
 * 支持两种寻址方式: 立即数寻址、直接寻址
 */

/*
 * CPU仿真器（简化版）- 修复版
 * 修复了条件跳转逻辑和程序流程
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define MEM_SIZE 256        // 数据内存大小
#define PROG_SIZE 256       // 程序存储区大小
#define REG_COUNT 4         // 寄存器数（R0-R3）

// =============================
//  指令集定义
// =============================
typedef enum {
    OP_NOP   = 0,    // 空操作
    OP_LOAD  = 1,    // 取数到ACC
    OP_STORE = 2,    // ACC存回内存
    OP_ADD   = 3,    // 加法
    OP_SUB   = 4,    // 减法
    OP_MUL   = 5,    // 乘法
    OP_JUMP  = 6,    // 无条件跳转
    OP_JZ    = 7,    // 条件跳转（ACC==0）
    OP_HALT  = 8     // 停机
} Opcode;

// 寻址方式定义
typedef enum {
    MODE_DIR = 0,    // 直接寻址（访问内存）
    MODE_IMM = 1     // 立即数寻址
} AddrMode;

// 指令格式
typedef struct {
    uint8_t opcode;     // 操作码
    uint8_t mode;       // 寻址方式
    int32_t operand;    // 操作数
} Instr;

// =============================
//  CPU结构体
// =============================
typedef struct {
    int PC;                          // 程序计数器
    int ACC;                         // 累加器
    int regs[REG_COUNT];             // 通用寄存器R0-R3
    int data_mem[MEM_SIZE];          // 数据内存
    Instr prog_mem[PROG_SIZE];       // 程序内存（存放指令）
    int prog_len;                    // 程序长度
    bool running;                    // CPU运行状态
    bool trace;                      // 是否打印执行轨迹
} CPU;

// =============================
//  ALU模块（算术逻辑运算）
// =============================
int alu_add(int a, int b) { return a + b; }
int alu_sub(int a, int b) { return a - b; }
int alu_mul(int a, int b) { return a * b; }

// =============================
//  CPU初始化
// =============================
void cpu_init(CPU *cpu, bool trace) {
    cpu->PC = 0;
    cpu->ACC = 0;
    cpu->prog_len = 0;
    cpu->running = false;
    cpu->trace = trace;
    for (int i = 0; i < REG_COUNT; i++) cpu->regs[i] = 0;
    for (int i = 0; i < MEM_SIZE; i++) cpu->data_mem[i] = 0;
    for (int i = 0; i < PROG_SIZE; i++) {
        cpu->prog_mem[i].opcode = OP_NOP;
        cpu->prog_mem[i].mode = MODE_IMM;
        cpu->prog_mem[i].operand = 0;
    }
}

// =============================
//  加载程序到CPU
// =============================
void cpu_load_program(CPU *cpu, Instr *program, int length) {
    cpu->prog_len = length;
    for (int i = 0; i < length; i++) {
        cpu->prog_mem[i] = program[i];
    }
    cpu->PC = 0;
    cpu->running = true;
}

// =============================
//  取操作数
// =============================
int get_operand_value(CPU *cpu, Instr *ins) {
    if (ins->mode == MODE_IMM) {
        return ins->operand;                // 立即数寻址
    } else {
        // 直接寻址：操作数是内存地址
        if (ins->operand >= 0 && ins->operand < MEM_SIZE) {
            return cpu->data_mem[ins->operand];
        } else {
            printf("内存访问越界：地址 %d\n", ins->operand);
            return 0;
        }
    }
}

// =============================
//  执行一条指令（控制器）
// =============================
void cpu_execute(CPU *cpu, Instr *ins) {
    switch (ins->opcode) {
        case OP_NOP:
            // 空操作，什么都不做
            break;
            
        case OP_LOAD:
            cpu->ACC = get_operand_value(cpu, ins);
            if (cpu->trace) {
                printf("  LOAD: ACC = %d\n", cpu->ACC);
            }
            break;
            
        case OP_STORE:
            if (ins->operand >= 0 && ins->operand < MEM_SIZE) {
                cpu->data_mem[ins->operand] = cpu->ACC;
                if (cpu->trace) {
                    printf("  STORE: mem[%d] = %d\n", ins->operand, cpu->ACC);
                }
            } else {
                printf("内存写入越界：地址 %d\n", ins->operand);
            }
            break;
            
        case OP_ADD: {
            int value = get_operand_value(cpu, ins);
            int old_acc = cpu->ACC;
            cpu->ACC = alu_add(cpu->ACC, value);
            if (cpu->trace) {
                printf("  ADD: %d + %d = %d\n", old_acc, value, cpu->ACC);
            }
            break;
        }
            
        case OP_SUB: {
            int value = get_operand_value(cpu, ins);
            int old_acc = cpu->ACC;
            cpu->ACC = alu_sub(cpu->ACC, value);
            if (cpu->trace) {
                printf("  SUB: %d - %d = %d\n", old_acc, value, cpu->ACC);
            }
            break;
        }
            
        case OP_MUL: {
            int value = get_operand_value(cpu, ins);
            int old_acc = cpu->ACC;
            cpu->ACC = alu_mul(cpu->ACC, value);
            if (cpu->trace) {
                printf("  MUL: %d * %d = %d\n", old_acc, value, cpu->ACC);
            }
            break;
        }
            
        case OP_JUMP:
            if (cpu->trace) {
                printf("  JUMP: PC = %d\n", ins->operand);
            }
            cpu->PC = ins->operand;
            break;
            
        case OP_JZ:
            if (cpu->trace) {
                printf("  JZ: ACC=%d, 条件%s成立\n", cpu->ACC, cpu->ACC == 0 ? "" : "不");
            }
            if (cpu->ACC == 0) {
                cpu->PC = ins->operand;
            }
            break;
            
        case OP_HALT:
            if (cpu->trace) {
                printf("  HALT: 程序结束\n");
            }
            cpu->running = false;
            break;
            
        default:
            printf("未知操作码：%d\n", ins->opcode);
            cpu->running = false;
    }
}

// =============================
//  CPU主循环（取指-译码-执行）
// =============================
void cpu_run(CPU *cpu) {
    int max_cycles = 1000;  // 防止无限循环
    int cycles = 0;
    
    cpu->running = true;
    while (cpu->running && cycles < max_cycles) {
        if (cpu->PC >= cpu->prog_len) {
            printf("程序计数器越界：PC=%d, 程序长度=%d\n", cpu->PC, cpu->prog_len);
            break;
        }
        
        Instr ins = cpu->prog_mem[cpu->PC];
        if (cpu->trace) {
            printf("[PC=%02d] OPC=%d MODE=%d OP=%d | ACC=%d",
                   cpu->PC, ins.opcode, ins.mode, ins.operand, cpu->ACC);
        }
        
        // 保存当前PC，用于判断是否需要自增
        int current_pc = cpu->PC;
        
        // 执行指令（可能会修改PC）
        cpu_execute(cpu, &ins);
        
        // 如果PC没有被跳转指令修改，则指向下一条指令
        if (cpu->PC == current_pc) {
            cpu->PC++;
        }
        
        cycles++;
        
        if (cpu->trace) {
            printf("\n");
        }
    }
    
    if (cycles >= max_cycles) {
        printf("警告：达到最大循环次数，强制停止\n");
    }
}

// =============================
//  辅助：快速构造一条指令
// =============================
Instr make_instr(uint8_t op, uint8_t mode, int operand) {
    Instr i;
    i.opcode = op;
    i.mode = mode;
    i.operand = operand;
    return i;
}

// =============================
//  sum.asm（累加1~N）- 修复版
//  结果存放在内存[0]
// =============================
void init_sum_program(Instr program[]) {
    // 更清晰的累加算法：
    // result = 0
    // counter = N
    // while counter > 0:
    //   result = result + counter
    //   counter = counter - 1
    
    program[0] = make_instr(OP_LOAD, MODE_IMM, 0);   // ACC = 0
    program[1] = make_instr(OP_STORE, MODE_DIR, 0);  // mem[0] = 0 (result)
    
    program[2] = make_instr(OP_LOAD, MODE_DIR, 1);   // ACC = mem[1] (counter)
    program[3] = make_instr(OP_JZ, MODE_IMM, 11);    // if counter == 0 -> HALT
    
    program[4] = make_instr(OP_LOAD, MODE_DIR, 0);   // ACC = result
    program[5] = make_instr(OP_ADD, MODE_DIR, 1);    // ACC = result + counter
    program[6] = make_instr(OP_STORE, MODE_DIR, 0);  // result = ACC
    
    program[7] = make_instr(OP_LOAD, MODE_DIR, 1);   // ACC = counter
    program[8] = make_instr(OP_SUB, MODE_IMM, 1);    // counter = counter - 1
    program[9] = make_instr(OP_STORE, MODE_DIR, 1);  // mem[1] = counter
    
    program[10] = make_instr(OP_JUMP, MODE_IMM, 2);  // 回到判断
    program[11] = make_instr(OP_HALT, MODE_IMM, 0);  // 停机
}

// =============================
//  factorial.asm（N!）- 修复版
//  结果存放在内存[0]
// =============================
void init_factorial_program(Instr program[]) {
    // result = 1
    // counter = N
    // while counter > 0:
    //   result = result * counter
    //   counter = counter - 1
    
    program[0] = make_instr(OP_LOAD, MODE_IMM, 1);   // ACC = 1
    program[1] = make_instr(OP_STORE, MODE_DIR, 0);  // mem[0] = 1 (result)
    
    program[2] = make_instr(OP_LOAD, MODE_DIR, 1);   // ACC = mem[1] (counter)
    program[3] = make_instr(OP_JZ, MODE_IMM, 11);    // if counter == 0 -> HALT
    
    program[4] = make_instr(OP_LOAD, MODE_DIR, 0);   // ACC = result
    program[5] = make_instr(OP_MUL, MODE_DIR, 1);    // ACC = result * counter
    program[6] = make_instr(OP_STORE, MODE_DIR, 0);  // result = ACC
    
    program[7] = make_instr(OP_LOAD, MODE_DIR, 1);   // ACC = counter
    program[8] = make_instr(OP_SUB, MODE_IMM, 1);    // counter = counter - 1
    program[9] = make_instr(OP_STORE, MODE_DIR, 1);  // mem[1] = counter
    
    program[10] = make_instr(OP_JUMP, MODE_IMM, 2);  // 回到判断
    program[11] = make_instr(OP_HALT, MODE_IMM, 0);  // 停机
}

// =============================
//  准备程序：设置初始内存
// =============================
void prepare_sum(CPU *cpu, int N) {
    Instr program_sum[12];
    init_sum_program(program_sum);
    cpu_load_program(cpu, program_sum, 12);
    cpu->data_mem[1] = N; // counter = N
    cpu->data_mem[0] = 0; // result = 0
}

void prepare_factorial(CPU *cpu, int N) {
    Instr program_factorial[12];
    init_factorial_program(program_factorial);
    cpu_load_program(cpu, program_factorial, 12);
    cpu->data_mem[1] = N; // counter = N
    cpu->data_mem[0] = 1; // result = 1
}

// =============================
//  主函数
// =============================
int main() {
    CPU cpu;
    
    int N, choice;
    printf("=== CPU仿真器测试 ===\n");
    printf("请输入 N 的值：");
    scanf("%d", &N);
    printf("选择测试程序：1. 累加  2. 阶乘 ：");
    scanf("%d", &choice);
    
    bool trace = false;  // 开启执行轨迹

    if (choice == 1) {
        printf("\n=== 运行累加程序 (1~%d) ===\n", N);
        cpu_init(&cpu, trace);
        prepare_sum(&cpu, N);
        cpu_run(&cpu);
        printf("\n累加 1~%d 的结果：%d\n", N, cpu.data_mem[0]);
        printf("期望结果：%d\n", N * (N + 1) / 2);
    } else {
        printf("\n=== 运行阶乘程序 (%d!) ===\n", N);
        cpu_init(&cpu, trace);
        prepare_factorial(&cpu, N);
        cpu_run(&cpu);
        printf("\n%d 的阶乘结果：%d\n", N, cpu.data_mem[0]);
        
        // 计算期望结果
        int expected = 1;
        for (int i = 1; i <= N; i++) {
            expected *= i;
        }
        printf("期望结果：%d\n", expected);
    }

    return 0;
}
