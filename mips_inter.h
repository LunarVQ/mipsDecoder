#ifndef MIPS_H
#define MIPS_H

#include <stdint.h>

// Global register naming
extern const char* regs[32];

void decode_instruction(uint32_t inst);
uint32_t encode_instruction(char* line);

// Helper for register mapping
int find_reg_idx(const char* name);

#endif
