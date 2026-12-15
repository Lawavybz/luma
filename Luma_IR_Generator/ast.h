#ifndef LUMA_AST_H
#define LUMA_AST_H

typedef struct ASTNode {
    char *type;
    char *value;
    struct ASTNode **children;
    int child_count;
    int child_capacity;
} ASTNode;

#endif
