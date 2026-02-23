#include <stdio.h>
#include "vm.h"
#include "asmvm.h"

void lasm_runinstruction(LasmVM *ctx, char *inst) {
    if (!ctx || !inst) return;

    uint8_t opcode = (uint8_t)inst[0];
    if (opcode >= OP_COUNT) {
        fprintf(stderr, "Invalid opcode: 0x%02x\n", opcode);
        return;
    }

    uint8_t param1 = (uint8_t)inst[1];
    uint8_t param2 = (uint8_t)inst[2];
    uint8_t param3 = (uint8_t)inst[3];

    LasmInstruction fn = ISA[opcode];
    if (fn) {
        fn(ctx, param1, param2, param3);
    }
}

void lasm_runstr(LasmVM *ctx, char *code, int size) {
    if (!ctx || !code) return;
    for (; size >= 4; size -= 4) {
        lasm_runinstruction(ctx, code);
        code += 4;
    }
}
