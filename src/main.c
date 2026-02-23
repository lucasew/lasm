#include <stdio.h>
#include <stdlib.h>
#include "vm.h"
#include "asmvm.h"

int main() {
    LasmVM *ctx = lasm_init(10); // Inicializa uma VM com 10 bytes de capacidade na RAM
    if (!ctx) {
        fprintf(stderr, "Failed to initialize VM\n");
        return 1;
    }

    // OP_ADDI R0(3), 4, R4(7) -> Reg[R4] = Reg[R0] + 4
    lasm_runstr(ctx, "\x03\x03\x04\x07", 4);

    // OP_ADD R0(3), R4(7), MAR(1) -> Reg[MAR] = Reg[R0] + Reg[R4]
    lasm_runstr(ctx, "\x02\x03\x07\x01", 4);

    // OP_ADD MAR(1), R4(7), MDR(2) -> Reg[MDR] = Reg[MAR] + Reg[R4]
    lasm_runstr(ctx, "\x02\x01\x07\x02", 4);

    // OP_SW (args ignored) -> RAM[Reg[MAR]] = Reg[MDR]
    lasm_runstr(ctx, "\x01\x00\x00\x00", 4);

    lasm_print_state(ctx);
    lasm_destroy(ctx);
    return 0;
}
