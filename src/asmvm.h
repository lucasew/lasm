#ifndef LASM_RUN_H
#define LASM_RUN_H

#include "vm.h"

void lasm_runstr(LasmVM *ctx, char *code, int size);

void lasm_runinstruction(LasmVM *ctx, char *inst);

#endif
