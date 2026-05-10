// sISA模拟器
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// sISA:
// PC位宽为4位, 初值为0
// GPR有4个, 位宽均为8位
// 支持如下3条指令
//  7  6 5  4 3   2 1   0
// +----+----+-----+-----+
// | 00 | rd | rs1 | rs2 | R[rd]=R[rs1]+R[rs2]       add指令, 寄存器相加
// +----+----+-----+-----+
// | 01 | rd |   0000    | out rd                    输出R[rd]
// +----+----+-----+-----+
// | 10 | rd |    imm    | R[rd]=imm                 li指令, 装入立即数, 高位补0
// +----+----+-----+-----+
// | 11 |   addr   | rs2 | if (R[0]!=R[rs2]) PC=addr bner0指令, 若不等于R[0]则跳转
// +----+----------+-----+

static uint8_t PC = 0;
static uint8_t R[4] = {0};
static uint8_t M[16] = {0};

// 取指 - 直接根据PC索引内存M, 即可取出一条指令
// 译码 - 通过C语言的位运算抽取出指令的opcode字段, 并检查属于哪一条指令; 然后根据指令格式抽取出操作数字段, 并获得相应的操作数
// 执行 - 若执行的指令不是bner0, 则将结果写回目的寄存器; 否则, 根据判断情况决定是否进行跳转
// 更新PC - 若不跳转, 则让PC加1
static void inst_cycle() {
    uint8_t inst = M[PC];

    uint8_t opcode = (inst & 0xC0) >> 6;
    uint8_t rd = (inst & 0x30) >> 4;
    uint8_t rs1 = (inst & 0x0C) >> 2;
    uint8_t rs2 = (inst & 0x03);
    uint8_t imm = (inst & 0x0F);
    uint8_t addr = (inst & 0x3C) >> 2;
    
    switch (opcode)
    {
    case 0x00: {
        // add
        R[rd] = R[rs1] + R[rs2];
        PC += 1;
        break;
    }
        
    case 0x01: {
        // out
        printf("%d\n", R[rd]);
        PC += 1;
        break;
    }

    case 0x02: {
        // li
        R[rd] = imm;
        PC += 1;
        break;
    }

    case 0x03: {
        // bner0
        if (R[0] != R[rs2])
            PC = addr;
        else
            PC += 1;
        break;
    }

    default: {
        printf("Unknown opcode: 0x%02X\n", opcode);
        break;
    }
        
    }
}

static void load_sum(int n) {
    // 使用倒数求和，避免 n=15 时 n+1 溢出 4 位立即数:
    // R0 = n, R1 = sum, R2 = 0, R3 = 0xFF(-1)
    // loop:
    //   R1 = R1 + R0
    //   R0 = R0 - 1
    //   if (R0 != 0) goto loop
    //   out R1
    //
    // 其中 R3 通过 15 -> 30 -> 60 -> 120 -> 240 -> 255 合成。
    M[0] = 0x90;              // li  R1, 0
    M[1] = 0x8F;              // li  R0, 15
    M[2] = 0x00;              // add R0, R0, R0 -> 30
    M[3] = 0x00;              // add R0, R0, R0 -> 60
    M[4] = 0x00;              // add R0, R0, R0 -> 120
    M[5] = 0x00;              // add R0, R0, R0 -> 240
    M[6] = 0xBF;              // li  R3, 15
    M[7] = 0x03;              // add R0, R0, R3 -> 255
    M[8] = 0x31;              // add R3, R0, R1 -> R3 = 255
    M[9] = 0x80 | (0x0F & n); // li  R0, n
    M[10] = 0xA0;             // li  R2, 0
    M[11] = 0x14;             // add R1, R1, R0
    M[12] = 0x03;             // add R0, R0, R3 -> R0--
    M[13] = 0xEE;             // bner0 11, R2
    M[14] = 0x50;             // out R1
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s [n]\n", argv[0]);
        return -1;
    }

    int n = atoi(argv[1]);
    if (n < 1 || n > 15) {
        printf("n must be in [1, 15]\n");
        return -1;
    }

    load_sum(n);

    int cycles = 12 + 3 * n;
    for (int i = 0; i < cycles; i++) {
        inst_cycle();
    }

    printf("n=%d, sum=%d\n", n, (1 + n) * n / 2);
    return 0;
}
