#include "ir.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct IRBinding {
    char *source_name;
    char *ir_name;
    struct IRBinding *next;
} IRBinding;

typedef struct IRScope {
    IRBinding *bindings;
    struct IRScope *parent;
} IRScope;

typedef struct {
    FILE *stream;
    unsigned next_temp;
    unsigned next_label;
    unsigned next_variable;
    IRScope *scope;
    int failed;
} IRContext;

static char *copy_text(const char *text)
{
    size_t size = strlen(text) + 1;
    char *copy = (char *)malloc(size);
    if (copy == NULL) return NULL;
    memcpy(copy, text, size);
    return copy;
}

static int is_type(const ASTNode *node, const char *type)
{
    return node != NULL && strcmp(node->type, type) == 0;
}

static void emit(IRContext *context, const char *format, ...)
{
    va_list args;
    if (context->failed) return;
    va_start(args, format);
    if (vfprintf(context->stream, format, args) < 0) context->failed = 1;
    va_end(args);
}

static char *new_temp(IRContext *context)
{
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "t%u", ++context->next_temp);
    return copy_text(buffer);
}

static unsigned new_label(IRContext *context)
{
    return ++context->next_label;
}

static void scope_push(IRContext *context)
{
    IRScope *scope = (IRScope *)calloc(1, sizeof(IRScope));
    if (scope == NULL) {
        context->failed = 1;
        return;
    }
    scope->parent = context->scope;
    context->scope = scope;
}

static void scope_pop(IRContext *context)
{
    IRScope *scope = context->scope;
    IRBinding *binding;
    if (scope == NULL) return;
    binding = scope->bindings;
    while (binding != NULL) {
        IRBinding *next = binding->next;
        free(binding->source_name);
        free(binding->ir_name);
        free(binding);
        binding = next;
    }
    context->scope = scope->parent;
    free(scope);
}

static const char *find_variable(IRContext *context, const char *source_name)
{
    IRScope *scope;
    for (scope = context->scope; scope != NULL; scope = scope->parent) {
        IRBinding *binding;
        for (binding = scope->bindings; binding != NULL; binding = binding->next) {
            if (strcmp(binding->source_name, source_name) == 0) return binding->ir_name;
        }
    }
    return source_name;
}

static const char *add_variable(IRContext *context, const char *source_name)
{
    char buffer[256];
    IRBinding *binding;
    if (context->scope == NULL) {
        context->failed = 1;
        return source_name;
    }
    snprintf(buffer, sizeof(buffer), "%s$v%u", source_name, ++context->next_variable);
    binding = (IRBinding *)calloc(1, sizeof(IRBinding));
    if (binding == NULL) {
        context->failed = 1;
        return source_name;
    }
    binding->source_name = copy_text(source_name);
    binding->ir_name = copy_text(buffer);
    if (binding->source_name == NULL || binding->ir_name == NULL) {
        free(binding->source_name);
        free(binding->ir_name);
        free(binding);
        context->failed = 1;
        return source_name;
    }
    binding->next = context->scope->bindings;
    context->scope->bindings = binding;
    return binding->ir_name;
}

static char *emit_expression(IRContext *context, const ASTNode *node);
static void emit_statement(IRContext *context, const ASTNode *node);

static const char *binary_operator(const ASTNode *node)
{
    if (is_type(node, "Add")) return "+";
    if (is_type(node, "Subtract")) return "-";
    if (is_type(node, "Multiply")) return "*";
    if (is_type(node, "Divide")) return "/";
    if (is_type(node, "Remainder")) return "%";
    if (is_type(node, "Equal")) return "==";
    if (is_type(node, "NotEqual")) return "!=";
    if (is_type(node, "Less")) return "<";
    if (is_type(node, "LessEqual")) return "<=";
    if (is_type(node, "Greater")) return ">";
    if (is_type(node, "GreaterEqual")) return ">=";
    if (is_type(node, "And")) return "&&";
    if (is_type(node, "Or")) return "||";
    return NULL;
}

static char *emit_call(IRContext *context, const ASTNode *node)
{
    const ASTNode *callee = node->child_count > 0 ? node->children[0] : NULL;
    const ASTNode *arguments = node->child_count > 1 ? node->children[1] : NULL;
    char **values;
    int count = arguments == NULL ? 0 : arguments->child_count;
    int i;
    char *result;

    if (!is_type(callee, "Identifier") || callee->value == NULL) {
        context->failed = 1;
        return NULL;
    }
    values = count == 0 ? NULL : (char **)calloc((size_t)count, sizeof(char *));
    if (count > 0 && values == NULL) {
        context->failed = 1;
        return NULL;
    }
    for (i = 0; i < count; ++i) {
        values[i] = emit_expression(context, arguments->children[i]);
        if (values[i] == NULL) context->failed = 1;
    }
    for (i = 0; i < count; ++i) emit(context, "param %s\n", values[i] == NULL ? "<error>" : values[i]);
    result = new_temp(context);
    if (result == NULL) context->failed = 1;
    if (result != NULL) emit(context, "%s = call %s, %d\n", result, callee->value, count);
    for (i = 0; i < count; ++i) free(values[i]);
    free(values);
    return result;
}

static char *emit_expression(IRContext *context, const ASTNode *node)
{
    char *left;
    char *right;
    char *result;
    const char *op;

    if (node == NULL) {
        context->failed = 1;
        return NULL;
    }
    if (is_type(node, "Identifier") || is_type(node, "NumberLiteral") ||
        is_type(node, "DecimalLiteral") || is_type(node, "TextLiteral") ||
        is_type(node, "BooleanLiteral")) {
        if (node->value == NULL) return copy_text("<missing>");
        if (is_type(node, "Identifier")) return copy_text(find_variable(context, node->value));
        return copy_text(node->value);
    }
    if (is_type(node, "Grouping")) {
        return node->child_count > 0 ? emit_expression(context, node->children[0]) : NULL;
    }
    if (is_type(node, "Call")) return emit_call(context, node);
    if (is_type(node, "Assign")) {
        const ASTNode *target = node->child_count > 0 ? node->children[0] : NULL;
        right = node->child_count > 1 ? emit_expression(context, node->children[1]) : NULL;
        if (!is_type(target, "Identifier") || target->value == NULL || right == NULL) {
            free(right);
            context->failed = 1;
            return NULL;
        }
        emit(context, "%s = %s\n", find_variable(context, target->value), right);
        free(right);
        return copy_text(target->value);
    }
    if (is_type(node, "Not") || is_type(node, "Negate")) {
        left = node->child_count > 0 ? emit_expression(context, node->children[0]) : NULL;
        result = new_temp(context);
        if (left == NULL || result == NULL) {
            free(left);
            free(result);
            context->failed = 1;
            return NULL;
        }
        emit(context, "%s = %s%s\n", result, is_type(node, "Not") ? "!" : "-", left);
        free(left);
        return result;
    }
    op = binary_operator(node);
    if (op != NULL && node->child_count >= 2) {
        left = emit_expression(context, node->children[0]);
        right = emit_expression(context, node->children[1]);
        result = new_temp(context);
        if (left == NULL || right == NULL || result == NULL) {
            free(left);
            free(right);
            free(result);
            context->failed = 1;
            return NULL;
        }
        emit(context, "%s = %s %s %s\n", result, left, op, right);
        free(left);
        free(right);
        return result;
    }

    context->failed = 1;
    return NULL;
}

static void emit_block_contents(IRContext *context, const ASTNode *block)
{
    const ASTNode *statements;
    int i;
    if (block == NULL || block->child_count == 0) return;
    statements = block->children[0];
    for (i = 0; statements != NULL && i < statements->child_count; ++i) {
        emit_statement(context, statements->children[i]);
    }
}

static void emit_mission(IRContext *context, const ASTNode *mission)
{
    const ASTNode *return_type = mission->child_count > 0 ? mission->children[0] : NULL;
    const ASTNode *name = mission->child_count > 1 ? mission->children[1] : NULL;
    const ASTNode *parameters = mission->child_count > 2 ? mission->children[2] : NULL;
    const ASTNode *body = mission->child_count > 3 ? mission->children[3] : NULL;
    int i;

    if (!is_type(return_type, "Type") || !is_type(name, "Identifier") || name->value == NULL) {
        context->failed = 1;
        return;
    }
    emit(context, "\nfunction %s %s\n", return_type->value, name->value);
    scope_push(context);
    for (i = 0; parameters != NULL && i < parameters->child_count; ++i) {
        const ASTNode *parameter = parameters->children[i];
        const ASTNode *type = parameter != NULL && parameter->child_count > 0 ? parameter->children[0] : NULL;
        const ASTNode *id = parameter != NULL && parameter->child_count > 1 ? parameter->children[1] : NULL;
        if (is_type(type, "Type") && is_type(id, "Identifier")) {
            const char *ir_name = add_variable(context, id->value);
            emit(context, "paramdecl %s %s\n", type->value, ir_name);
        } else {
            context->failed = 1;
        }
    }
    scope_push(context);
    emit_block_contents(context, body);
    scope_pop(context);
    emit(context, "end function %s\n", name->value);
    scope_pop(context);
}

static void emit_statement(IRContext *context, const ASTNode *node)
{
    char *value;
    unsigned first_label;
    unsigned second_label;
    int i;

    if (node == NULL) {
        context->failed = 1;
        return;
    }
    if (is_type(node, "Program")) {
        for (i = 0; i < node->child_count; ++i) emit_statement(context, node->children[i]);
    } else if (is_type(node, "Declarations") || is_type(node, "Statements")) {
        for (i = 0; i < node->child_count; ++i) emit_statement(context, node->children[i]);
    } else if (is_type(node, "MissionDecl")) {
        emit_mission(context, node);
    } else if (is_type(node, "Block")) {
        scope_push(context);
        emit_block_contents(context, node);
        scope_pop(context);
    } else if (is_type(node, "VarDecl")) {
        const ASTNode *type = node->child_count > 0 ? node->children[0] : NULL;
        const ASTNode *name = node->child_count > 1 ? node->children[1] : NULL;
        if (!is_type(type, "Type") || !is_type(name, "Identifier") || name->value == NULL) {
            context->failed = 1;
            return;
        }
        {
            const char *ir_name = add_variable(context, name->value);
            emit(context, "var %s %s\n", type->value, ir_name);
            if (node->child_count > 2) {
                value = emit_expression(context, node->children[2]);
                if (value == NULL) context->failed = 1;
                else emit(context, "%s = %s\n", ir_name, value);
                free(value);
            }
        }
    } else if (is_type(node, "Assign")) {
        (void)emit_expression(context, node);
    } else if (is_type(node, "Input")) {
        const ASTNode *name = node->child_count > 0 ? node->children[0] : NULL;
        if (!is_type(name, "Identifier") || name->value == NULL) context->failed = 1;
        else emit(context, "read %s\n", find_variable(context, name->value));
    } else if (is_type(node, "Output")) {
        if (node->child_count == 0) {
            emit(context, "print\n");
        } else {
            value = emit_expression(context, node->children[0]);
            if (value == NULL) context->failed = 1;
            else emit(context, "print %s\n", value);
            free(value);
        }
    } else if (is_type(node, "Send")) {
        if (node->child_count == 0) {
            emit(context, "return\n");
        } else {
            value = emit_expression(context, node->children[0]);
            if (value == NULL) context->failed = 1;
            else emit(context, "return %s\n", value);
            free(value);
        }
    } else if (is_type(node, "Whenever")) {
        value = node->child_count > 0 ? emit_expression(context, node->children[0]) : NULL;
        first_label = new_label(context);
        if (value == NULL) context->failed = 1;
        else emit(context, "ifFalse %s goto L%u\n", value, first_label);
        free(value);
        if (node->child_count > 1) emit_statement(context, node->children[1]);
        emit(context, "L%u:\n", first_label);
    } else if (is_type(node, "WheneverOtherwise")) {
        value = node->child_count > 0 ? emit_expression(context, node->children[0]) : NULL;
        first_label = new_label(context);
        second_label = new_label(context);
        if (value == NULL) context->failed = 1;
        else emit(context, "ifFalse %s goto L%u\n", value, first_label);
        free(value);
        if (node->child_count > 1) emit_statement(context, node->children[1]);
        emit(context, "goto L%u\nL%u:\n", second_label, first_label);
        if (node->child_count > 2) emit_statement(context, node->children[2]);
        emit(context, "L%u:\n", second_label);
    } else if (is_type(node, "Repeat")) {
        first_label = new_label(context);
        second_label = new_label(context);
        emit(context, "L%u:\n", first_label);
        value = node->child_count > 0 ? emit_expression(context, node->children[0]) : NULL;
        if (value == NULL) context->failed = 1;
        else emit(context, "ifFalse %s goto L%u\n", value, second_label);
        free(value);
        if (node->child_count > 1) emit_statement(context, node->children[1]);
        emit(context, "goto L%u\nL%u:\n", first_label, second_label);
    } else if (is_type(node, "ExprStmt")) {
        if (node->child_count > 0) {
            value = emit_expression(context, node->children[0]);
            free(value);
        }
    } else {
        context->failed = 1;
    }
}

int ir_generate(const ASTNode *program, FILE *stream)
{
    IRContext context;
    memset(&context, 0, sizeof(context));
    context.stream = stream;
    if (!is_type(program, "Program")) return 1;
    scope_push(&context);

    emit(&context, "# Luma machine-independent three-address code\n");
    emit_statement(&context, program);
    scope_pop(&context);
    return context.failed || ferror(stream) ? 1 : 0;
}
