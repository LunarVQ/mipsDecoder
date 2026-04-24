#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Function to decode a 32-bit MIPS instruction and print the assembly
void decode_mips(uint32_t inst) {
    // Partition the instruction using bitwise operations
    uint32_t op    = inst >> 26;
    uint32_t rs    = (inst >> 21) & 0x1F;
    uint32_t rt    = (inst >> 16) & 0x1F;
    uint32_t rd    = (inst >> 11) & 0x1F;
    uint32_t funct = inst & 0x3F;

    // Cast to signed 16-bit integer for proper sign extension
    int16_t  imm   = inst & 0xFFFF;
    uint32_t jsec  = inst & 0x03FFFFFF;

    // Handle exactly zero (often used as a NOP or delay slot)
    if (inst == 0) {
        printf("nop\n");
        return;
    }

    //  Decode based on opcode
    if (op == 0x00) {
        // R-Type Instructions
        switch(funct) {
            case 0x20: printf("add $%u, $%u, $%u\n", rd, rs, rt); break;
            case 0x22: printf("sub $%u, $%u, $%u\n", rd, rs, rt); break;
            case 0x24: printf("and $%u, $%u, $%u\n", rd, rs, rt); break;
            case 0x25: printf("or $%u, $%u, $%u\n", rd, rs, rt); break;
            case 0x2A: printf("slt $%u, $%u, $%u\n", rd, rs, rt); break;
            case 0x2B: printf("sltu $%u, $%u, $%u\n", rd, rs, rt); break;
            default:   printf("Unknown R-Type (funct: 0x%02X)\n", funct);
        }
    } else {
        // I-Type and J-Type Instructions
        switch(op) {
            case 0x08: printf("addi $%u, $%u, %d\n", rt, rs, imm); break;
            case 0x0A: printf("slti $%u, $%u, %d\n", rt, rs, imm); break;
            case 0x0B: printf("sltiu $%u, $%u, %d\n", rt, rs, imm); break;
            case 0x0F: printf("lui $%u, %d\n", rt, imm); break;
            case 0x23: printf("lw $%u, %d($%u)\n", rt, imm, rs); break;
            case 0x2B: printf("sw $%u, %d($%u)\n", rt, imm, rs); break;
            case 0x04: printf("beq $%u, $%u, %d\n", rs, rt, imm); break;
            case 0x02: printf("j %u\n", jsec); break;
            default:   printf("Unknown I/J-Type (op: 0x%02X)\n", op);
        }
    }
}

int main() {
    char line[256];
    uint32_t inst;

    // Read standard input line by line
    while (fgets(line, sizeof(line), stdin)) {
        // sscanf parses the first hex string it finds and ignores the rest
        if (sscanf(line, "%x", &inst) == 1) {
            printf("0x%08X:\t", inst);
            decode_mips(inst);
        }
    }

    return 0;
}