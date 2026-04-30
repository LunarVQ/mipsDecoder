#include "mips_inter.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

const char* regs[] = {
    "$zero", "$at", "$v0", "$v1", "$a0", "$a1", "$a2", "$a3",
    "$t0",   "$t1", "$t2", "$t3", "$t4", "$t5", "$t6", "$t7",
    "$s0",   "$s1", "$s2", "$s3", "$s4", "$s5", "$s6", "$s7",
    "$t8",   "$t9", "$k0", "$k1", "$gp", "$sp", "$fp", "$ra"
};

static int get_r(const char* n) {
    if (!n) return 0;
    while (*n && *n != '$') n++;
    for (int i = 0; i < 32; i++) if (!strncmp(n, regs[i], strlen(regs[i]))) return i;
    return 0;
}

void decode_instruction(uint32_t inst) {
    uint32_t op = inst >> 26;
    uint32_t rs = inst >> 21 & 31;
    uint32_t rt = inst >> 16 & 31;
    uint32_t rd = inst >> 11 & 31;
    uint32_t sh = inst >> 6 & 31;
    uint32_t f  = inst & 63;
    int16_t imm = (int16_t)inst;

    switch (op) {
        case 0x00:
            switch (f) {
                case 0x20: printf("add %s, %s, %s\n", regs[rd], regs[rs], regs[rt]); break;
                case 0x22: printf("sub %s, %s, %s\n", regs[rd], regs[rs], regs[rt]); break;
                case 0x00: printf("sll %s, %s, %u\n", regs[rd], regs[rt], sh);       break;
                case 0x02: printf("srl %s, %s, %u\n", regs[rd], regs[rt], sh);       break;
                default:   printf("unknown R-type 0x%x\n", f);
            } break;
        case 0x08: printf("addi %s, %s, %d\n", regs[rt], regs[rs], imm); break;
        case 0x23: printf("lw %s, %d(%s)\n", regs[rt], imm, regs[rs]);   break;
        case 0x2B: printf("sw %s, %d(%s)\n", regs[rt], imm, regs[rs]);   break;
        case 0x02: printf("j 0x%X\n", inst & 0x3FFFFFF);                 break;
        default:   printf("unknown opcode 0x%x\n", op);
    }
}

uint32_t encode_instruction(char* line) {
    char *tok = strtok(line, " ,\t\n\r"), *v1, *v2, *v3;
    if (!tok) return 0;

    v1 = strtok(NULL, " ,");
    v2 = strtok(NULL, " ,");
    v3 = strtok(NULL, " ,");

    if (!strcmp(tok, "add"))  return get_r(v2) << 21 | get_r(v3) << 16 | get_r(v1) << 11 | 0x20;
    if (!strcmp(tok, "sub"))  return get_r(v2) << 21 | get_r(v3) << 16 | get_r(v1) << 11 | 0x22;
    if (!strcmp(tok, "sll"))  return get_r(v2) << 16 | get_r(v1) << 11 | (atoi(v3) & 31) << 6;
    if (!strcmp(tok, "addi")) return 0x08 << 26 | get_r(v2) << 21 | get_r(v1) << 16 | (strtol(v3, NULL, 0) & 0xFFFF);
    if (!strcmp(tok, "lw"))   return 0x23 << 26 | get_r(strchr(v2, '(') + 1) << 21 | get_r(v1) << 16 | (strtol(v2, NULL, 0) & 0xFFFF);
    if (!strcmp(tok, "sw"))   return 0x2B << 26 | get_r(strchr(v2, '(') + 1) << 21 | get_r(v1) << 16 | (strtol(v2, NULL, 0) & 0xFFFF);
    if (!strcmp(tok, "j"))    return 0x02 << 26 | (strtoul(v1, NULL, 0) & 0x3FFFFFF);

    return 0;
}
