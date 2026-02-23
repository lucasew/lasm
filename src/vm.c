#include <stdio.h>
#include <stdlib.h>
#include "vm.h"

// Define struct lasm_vm here
struct lasm_vm {
    uint8_t reg[R_END];
    uint8_t *ram;
    uint8_t ram_size;
};

LasmVM *lasm_init(int ram_size) {
    if (ram_size < 0 || ram_size > 255) {
        return NULL;
    }

    LasmVM *ctx = malloc(sizeof(LasmVM));
    if (!ctx) {
        return NULL;
    }

    ctx->ram_size = (uint8_t)ram_size;
    ctx->ram = calloc(ram_size, sizeof(uint8_t));
    if (!ctx->ram) {
        free(ctx);
        return NULL;
    }

    // Initialize registers
    for (int i = 0; i < R_END; i++) {
        ctx->reg[i] = 0;
    }

    return ctx;
}

void lasm_destroy(LasmVM *ctx) {
    free(ctx->ram);
    free(ctx);
}

void lasm_print_state(LasmVM *ctx) {
    printf("PC: 0x%x ", ctx->reg[R_PC]);
    printf("MAR: 0x%x ", ctx->reg[R_MAR]);
    printf("MDR: 0x%x ", ctx->reg[R_MDR]);
    printf("REGS: ");
    int i;
    for (i = R0; i < R_END; i++) {
        printf(" 0x%x ", ctx->reg[i]);
    }
    printf("\nRAM #%i: [ ", ctx->ram_size);
    for (i = 0; i < ctx->ram_size; i++) {
        printf(" 0x%x ", ctx->ram[i]);
    }
    printf("]\n");
}

void lasm_lw(LasmVM *ctx, uint8_t a, uint8_t b, uint8_t c) {
    printf("LW!\n");
    ctx->reg[R_MDR] = ctx->ram[ctx->reg[R_MAR]];
}

void lasm_sw(LasmVM *ctx, uint8_t a, uint8_t b, uint8_t c) {
    printf("SW!\n");
    ctx->ram[ctx->reg[R_MAR]] = ctx->reg[R_MDR];
}

void lasm_addr(LasmVM *ctx, uint8_t ra, uint8_t rb, uint8_t rres) {
    printf("ADD $%x $%x $%x\n", ra, rb, rres);
    ctx->reg[rres] = ctx->reg[ra] + ctx->reg[rb];
}

void lasm_addi(LasmVM *ctx, uint8_t ra, uint8_t nb, uint8_t rres) {
    printf("ADD $%x %x $%x\n", ra, nb, rres);
    ctx->reg[rres] = ctx->reg[ra] + nb;
}

void lasm_subr(LasmVM *ctx, uint8_t ra, uint8_t rb, uint8_t rres) {
    printf("SUB $%x $%x $%x\n", ra, rb, rres);
    ctx->reg[rres] = ctx->reg[ra] - ctx->reg[rb];
}

void lasm_subi(LasmVM *ctx, uint8_t ra, uint8_t nb, uint8_t rres) {
    printf("SUB $%x %x $%x\n", ra, nb, rres);
    ctx->reg[rres] = ctx->reg[ra] - nb;
}

LasmInstruction ISA[OP_COUNT] = {
    [OP_LW] = lasm_lw,
    [OP_SW] = lasm_sw,
    [OP_ADD] = lasm_addr,
    [OP_ADDI] = lasm_addi,
    [OP_SUB] = lasm_subr,
    [OP_SUBI] = lasm_subi,
};
