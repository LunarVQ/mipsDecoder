#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mips_inter.h"

int main(void) {
    char buffer[256];
    uint32_t machine_code = 0;

    printf("MIPS Encoder/Decoder (Type 'exit' or 'quit' to stop)\n> ");

    // Standard I/O loop
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        // Strip newline safely
        buffer[strcspn(buffer, "\n")] = '\0';

        // Check for quit commands
        if (strcmp(buffer, "exit") == 0 || strcmp(buffer, "quit") == 0) {
            printf("Exiting...\n");
            break;
        }

        if (strlen(buffer) == 0) {
            printf("> ");
            continue;
        }

        // Hex or Assembly?
        if (buffer[0] == '0' && (buffer[1] == 'x' || buffer[1] == 'X')) {
            // Decoding
            uint32_t hex_val = (uint32_t)strtoul(buffer, NULL, 16);
            decode_instruction(hex_val);
        } else {
            // Encoding
            machine_code = encode_instruction(buffer);
            if (machine_code != 0) {
                printf("Machine Code: 0x%08X\n", machine_code);
            } else {
                printf("Error: Invalid assembly syntax.\n");
            }
        }
        printf("> ");
    }
    return 0;
}
