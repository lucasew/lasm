#ifndef LASM_RUN
#define LASM_RUN

#include "vm.h"

void lasm_runstr(lasmvm_t *ctx, const char *code, int size);

void lasm_runinstruction(lasmvm_t *ctx, const char *inst);

#endif
