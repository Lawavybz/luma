#ifndef LUMA_IR_H
#define LUMA_IR_H

#include <stdio.h>
#include "ast.h"

/* Writes machine-independent three-address code to stream. */
int ir_generate(const ASTNode *program, FILE *stream);

#endif
