#include "mips.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

const char* regs[32] = {
    "$zero", "$at", "$v0", "$v1", "$a0", "$a1", "$a2", "$a3",
    "$t0",   "$t1", "$t2", "$t3", "$t4", "$t5", "$t6", "$t7",
    "$s0",   "$s1", "$s2", "$s3", "$s4", "$s5", "$s6", "$s7",
    "$t8",   "$t9", "$k0", "$k1", "$gp", "$sp", "$fp", "$ra"
};

int find_reg_idx(const char* name) {
    if (!name) return 0;
    // Skip formatting characters like ' ', '(', or ','
    while (*name && !isalpha(*name) && *name != '$') name++;

    // Check symbolic names
    for (int i = 0; i < 32; i++) {
        if (strncmp(name, regs[i], strlen(regs[i])) == 0) return i;
    }
    // Check numeric names (e.g., "$16")
    if (name[0] == '$' && isdigit(name[1])) {
        int idx = atoi(&name[1]);
        return (idx >= 0 && idx < 32) ? idx : 0;
    }
    return 0;
}

void decode_instruction(uint32_t inst) {
    uint32_t op     = inst >> 26;
    uint32_t rs     = (inst >> 21) & 0x1F;
    uint32_t rt     = (inst >> 16) & 0x1F;
    uint32_t rd     = (inst >> 11) & 0x1F;
    uint32_t funct  = inst & 0x3F;
    int16_t  imm    = (int16_t)(inst & 0xFFFF);

    if (inst == 0) { printf("nop\n"); return; }

    if (op == 0) { // R-Type
        switch(funct) {
            case 0x20: printf("add %s, %s, %s\n", regs[rd], regs[rs], regs[rt]); break;
            case 0x22: printf("sub %s, %s, %s\n", regs[rd], regs[rs], regs[rt]); break;
            case 0x24: printf("and %s, %s, %s\n", regs[rd], regs[rs], regs[rt]); break;
            default:   printf("unknown R-type (0x%x)\n", funct);
        }
    } else { // I-Type
        switch(op) {
            case 0x08: printf("addi %s, %s, %d\n", regs[rt], regs[rs], imm); break;
            case 0x23: printf("lw %s, %d(%s)\n", regs[rt], imm, regs[rs]); break;
            case 0x2B: printf("sw %s, %d(%s)\n", regs[rt], imm, regs[rs]); break;
            default:   printf("unknown I-type (0x%x)\n", op);
        }
    }
}

uint32_t encode_instruction(char* line) {
    char* delim = " ,\t\n\r";
    char* mnemonic = strtok(line, delim);
    if (!mnemonic) return 0;

    if (strcmp(mnemonic, "add") == 0) {
        int rd = find_reg_idx(strtok(NULL, delim));
        int rs = find_reg_idx(strtok(NULL, delim));
        int rt = find_reg_idx(strtok(NULL, delim));
        return (0 << 26) | (rs << 21) | (rt << 16) | (rd << 11) | 0x20;
    }
    else if (strcmp(mnemonic, "addi") == 0) {
        int rt = find_reg_idx(strtok(NULL, delim));
        int rs = find_reg_idx(strtok(NULL, delim));
        char* imm_s = strtok(NULL, delim);
        int imm = imm_s ? (int)strtol(imm_s, NULL, 0) : 0;
        return (0x08 << 26) | (rs << 21) | (rt << 16) | (imm & 0xFFFF);
    }
    else if (strcmp(mnemonic, "lw") == 0 || strcmp(mnemonic, "sw") == 0) {
        uint32_t op = (mnemonic[0] == 'l') ? 0x23 : 0x2B;
        int rt = find_reg_idx(strtok(NULL, delim));
        char* mem = strtok(NULL, delim);
        if (!mem) return 0;

        int imm = (int)strtol(mem, NULL, 0);
        char* open_p = strchr(mem, '(');
        int rs = open_p ? find_reg_idx(open_p + 1) : 0;
        return (op << 26) | (rs << 21) | (rt << 16) | (imm & 0xFFFF);
    }
    return 0;
}
