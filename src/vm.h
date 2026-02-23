#ifndef LASM_VM_H
#define LASM_VM_H

#include <stdint.h>

// Forward declaration
typedef struct lasm_vm LasmVM;

// Register names
typedef enum {
    R_PC = 0,
    R_MAR = 1,
    R_MDR = 2,
    R0 = 3,
    R1 = 4,
    R2 = 5,
    R3 = 6,
    R4 = 7,
    R_END = 8
} LasmRegister;

// Opcodes
typedef enum {
    OP_LW = 0,
    OP_SW,
    OP_ADD,
    OP_ADDI,
    OP_SUB,
    OP_SUBI,
    OP_COUNT
} LasmOpcode;

// Instruction function pointer type
typedef void (*LasmInstruction)(LasmVM *ctx, uint8_t a, uint8_t b, uint8_t c);

// VM Functions
LasmVM *lasm_init(int ram_size);
void lasm_destroy(LasmVM *ctx);
void lasm_print_state(LasmVM *ctx);

// Instructions
void lasm_lw(LasmVM *ctx, uint8_t a, uint8_t b, uint8_t c);
void lasm_sw(LasmVM *ctx, uint8_t a, uint8_t b, uint8_t c);
void lasm_addr(LasmVM *ctx, uint8_t ra, uint8_t rb, uint8_t rres);
void lasm_addi(LasmVM *ctx, uint8_t ra, uint8_t nb, uint8_t rres);
void lasm_subr(LasmVM *ctx, uint8_t ra, uint8_t rb, uint8_t rres);
void lasm_subi(LasmVM *ctx, uint8_t ra, uint8_t nb, uint8_t rres);

// ISA table
extern LasmInstruction ISA[OP_COUNT];

#endif
