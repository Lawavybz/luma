#ifndef LUMA_SEMANTIC_H
#define LUMA_SEMANTIC_H

#include "ast.h"

/* Returns 0 when the AST passes semantic checks; otherwise returns 1. */
int semantic_analyze(const ASTNode *program);

#endif
