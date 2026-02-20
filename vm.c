#include "vm.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#define QT_REG (R_END - R_PC)

typedef struct lasm_vm {
  char reg[R_END - R_PC];
  char *ram;
  char ram_size;
} lasmvm_t;

lasmvm_t *lasm_init(int ram_size) {
  lasmvm_t *ctx = malloc(sizeof(lasmvm_t));
  assert(ram_size < 256); // Avoid overflow
  ctx->ram_size = (char)ram_size;
  ctx->ram = malloc(sizeof(char) * ram_size);
  int idx = 0;
  for (idx = 0; idx < ram_size; idx++) {
    if (idx < QT_REG) {
      ctx->reg[idx] = 0;
    }
    ctx->ram[idx] = 0;
  }
  return ctx;
}

void lasm_destroy(lasmvm_t *ctx) {
  free(ctx->ram);
  free(ctx);
}

void lasm_print_state(lasmvm_t *ctx) {
  printf("PC: 0x%x ", ctx->reg[R_PC]);
  printf("MAR: 0x%x ", ctx->reg[R_MAR]);
  printf("MDR: 0x%x ", ctx->reg[R_MDR]);
  printf("REGS: ");
  int idx = 0;
  for (idx = R0; idx < R_END; idx++) {
    printf(" 0x%x ", ctx->reg[idx]);
  }
  printf("\nRAM #%i: [ ", ctx->ram_size);
  for (idx = 0; idx < ctx->ram_size; idx++) {
    printf(" 0x%x ", ctx->ram[idx]);
  }
  printf("]\n");
}

void lasm_lw(lasmvm_t *ctx, char arg1, char arg2, char arg3) {
  (void)arg1;
  (void)arg2;
  (void)arg3;
  printf("LW!\n");
  ctx->reg[R_MDR] = ctx->ram[(int)ctx->reg[R_MAR]];
}

void lasm_sw(lasmvm_t *ctx, char arg1, char arg2, char arg3) {
  (void)arg1;
  (void)arg2;
  (void)arg3;
  printf("SW!\n");
  ctx->ram[(int)ctx->reg[R_MAR]] = ctx->reg[R_MDR];
}

void lasm_addr(lasmvm_t *ctx, char reg_a, char reg_b, char reg_res) {
  printf("ADD $%x $%x $%x\n", reg_a, reg_b, reg_res);
  ctx->reg[(int)reg_res] = (char)(ctx->reg[(int)reg_a] + ctx->reg[(int)reg_b]);
}

void lasm_addi(lasmvm_t *ctx, char reg_a, char num_b, char reg_res) {
  printf("ADD $%x %x $%x\n", reg_a, num_b, reg_res);
  ctx->reg[(int)reg_res] = (char)(ctx->reg[(int)reg_a] + num_b);
}

void lasm_subr(lasmvm_t *ctx, char reg_a, char reg_b, char reg_res) {
  printf("SUB $%x $%x $%x\n", reg_a, reg_b, reg_res);
  ctx->reg[(int)reg_res] = (char)(ctx->reg[(int)reg_a] - ctx->reg[(int)reg_b]);
}

void lasm_subi(lasmvm_t *ctx, char reg_a, char num_b, char reg_res) {
  printf("SUB $%x %x $%x\n", reg_a, num_b, reg_res);
  ctx->reg[(int)reg_res] = (char)(ctx->reg[(int)reg_a] - num_b);
}

void *ISA[] = {
    &lasm_lw, &lasm_sw, &lasm_addr, &lasm_addi, &lasm_subr, &lasm_subi,
};
