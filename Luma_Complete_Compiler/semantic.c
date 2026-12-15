#include "semantic.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    SEM_TYPE_ERROR,
    SEM_TYPE_NUM,
    SEM_TYPE_DECIMAL,
    SEM_TYPE_TEXT,
    SEM_TYPE_BOOL
} SemanticType;

typedef enum {
    SEM_SYMBOL_VARIABLE,
    SEM_SYMBOL_FUNCTION
} SemanticSymbolKind;

typedef struct SemanticSymbol {
    char *name;
    SemanticSymbolKind kind;
    SemanticType type;
    SemanticType *parameter_types;
    size_t parameter_count;
    int initialized;
    struct SemanticSymbol *next;
} SemanticSymbol;

typedef struct Scope {
    SemanticSymbol *symbols;
    struct Scope *parent;
} Scope;

typedef struct {
    Scope *global_scope;
    Scope *scope;
    SemanticSymbol *current_function;
    size_t current_function_sends;
    size_t error_count;
} SemanticContext;

static char *copy_string(const char *text)
{
    size_t length = strlen(text) + 1;
    char *copy = (char *)malloc(length);
    if (copy == NULL) {
        fprintf(stderr, "Out of memory during semantic analysis.\n");
        exit(EXIT_FAILURE);
    }
    memcpy(copy, text, length);
    return copy;
}

static int node_is(const ASTNode *node, const char *type)
{
    return node != NULL && strcmp(node->type, type) == 0;
}

static void report_error(SemanticContext *context, const char *format, ...)
{
    va_list args;
    ++context->error_count;
    fputs("SEMANTIC ERROR: ", stderr);
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);
    fputc('\n', stderr);
}

static const char *type_name(SemanticType type)
{
    switch (type) {
        case SEM_TYPE_NUM: return "num";
        case SEM_TYPE_DECIMAL: return "decimal";
        case SEM_TYPE_TEXT: return "text";
        case SEM_TYPE_BOOL: return "boolean";
        case SEM_TYPE_ERROR: return "unknown/error";
    }
    return "unknown/error";
}

static SemanticType type_from_node(const ASTNode *node)
{
    if (!node_is(node, "Type") || node->value == NULL) return SEM_TYPE_ERROR;
    if (strcmp(node->value, "num") == 0) return SEM_TYPE_NUM;
    if (strcmp(node->value, "decimal") == 0) return SEM_TYPE_DECIMAL;
    if (strcmp(node->value, "text") == 0) return SEM_TYPE_TEXT;
    return SEM_TYPE_ERROR;
}

static int is_numeric(SemanticType type)
{
    return type == SEM_TYPE_NUM || type == SEM_TYPE_DECIMAL;
}

static SemanticType numeric_result(SemanticType left, SemanticType right)
{
    return left == SEM_TYPE_DECIMAL || right == SEM_TYPE_DECIMAL
        ? SEM_TYPE_DECIMAL : SEM_TYPE_NUM;
}

static int can_assign(SemanticType destination, SemanticType source)
{
    if (destination == SEM_TYPE_ERROR || source == SEM_TYPE_ERROR) return 1;
    if (destination == SEM_TYPE_DECIMAL && source == SEM_TYPE_NUM) return 1;
    return destination == source;
}

static Scope *scope_push(SemanticContext *context)
{
    Scope *scope = (Scope *)calloc(1, sizeof(Scope));
    if (scope == NULL) {
        fprintf(stderr, "Out of memory during semantic analysis.\n");
        exit(EXIT_FAILURE);
    }
    scope->parent = context->scope;
    context->scope = scope;
    return scope;
}

static void scope_pop(SemanticContext *context)
{
    Scope *scope = context->scope;
    SemanticSymbol *symbol = scope->symbols;
    while (symbol != NULL) {
        SemanticSymbol *next = symbol->next;
        free(symbol->name);
        free(symbol->parameter_types);
        free(symbol);
        symbol = next;
    }
    context->scope = scope->parent;
    free(scope);
}

static SemanticSymbol *find_local(Scope *scope, const char *name)
{
    SemanticSymbol *symbol;
    for (symbol = scope->symbols; symbol != NULL; symbol = symbol->next) {
        if (strcmp(symbol->name, name) == 0) return symbol;
    }
    return NULL;
}

static SemanticSymbol *find_symbol(SemanticContext *context, const char *name)
{
    Scope *scope;
    for (scope = context->scope; scope != NULL; scope = scope->parent) {
        SemanticSymbol *symbol = find_local(scope, name);
        if (symbol != NULL) return symbol;
    }
    return NULL;
}

static SemanticSymbol *add_symbol(SemanticContext *context, Scope *scope,
                                  const char *name, SemanticSymbolKind kind,
                                  SemanticType type, int initialized)
{
    SemanticSymbol *symbol;
    if (find_local(scope, name) != NULL) {
        report_error(context, "'%s' is already declared in this scope.", name);
        return NULL;
    }
    symbol = (SemanticSymbol *)calloc(1, sizeof(SemanticSymbol));
    if (symbol == NULL) {
        fprintf(stderr, "Out of memory during semantic analysis.\n");
        exit(EXIT_FAILURE);
    }
    symbol->name = copy_string(name);
    symbol->kind = kind;
    symbol->type = type;
    symbol->initialized = initialized;
    symbol->next = scope->symbols;
    scope->symbols = symbol;
    return symbol;
}

static size_t mission_parameter_count(const ASTNode *mission)
{
    const ASTNode *parameters;
    if (mission == NULL || mission->child_count < 3) return 0;
    parameters = mission->children[2];
    return node_is(parameters, "Parameters") ? (size_t)parameters->child_count : 0;
}

static void register_missions(SemanticContext *context, const ASTNode *declarations)
{
    int i;
    for (i = 0; declarations != NULL && i < declarations->child_count; ++i) {
        const ASTNode *mission = declarations->children[i];
        const ASTNode *return_type;
        const ASTNode *name;
        const ASTNode *parameters;
        SemanticSymbol *symbol;
        int j;

        if (!node_is(mission, "MissionDecl") || mission->child_count < 4) continue;
        return_type = mission->children[0];
        name = mission->children[1];
        parameters = mission->children[2];
        if (!node_is(name, "Identifier") || name->value == NULL) continue;

        symbol = add_symbol(context, context->global_scope, name->value,
                            SEM_SYMBOL_FUNCTION, type_from_node(return_type), 1);
        if (symbol == NULL) continue;
        symbol->parameter_count = mission_parameter_count(mission);
        if (symbol->parameter_count > 0) {
            symbol->parameter_types = (SemanticType *)calloc(
                symbol->parameter_count, sizeof(SemanticType));
            if (symbol->parameter_types == NULL) {
                fprintf(stderr, "Out of memory during semantic analysis.\n");
                exit(EXIT_FAILURE);
            }
        }
        for (j = 0; parameters != NULL && j < parameters->child_count; ++j) {
            const ASTNode *parameter = parameters->children[j];
            symbol->parameter_types[j] = parameter != NULL && parameter->child_count > 0
                ? type_from_node(parameter->children[0]) : SEM_TYPE_ERROR;
        }
    }
}

static SemanticType analyze_expression(SemanticContext *context, const ASTNode *node);
static void analyze_statement(SemanticContext *context, const ASTNode *node);

static SemanticType analyze_identifier(SemanticContext *context, const ASTNode *node)
{
    SemanticSymbol *symbol = find_symbol(context, node->value == NULL ? "" : node->value);
    if (symbol == NULL) {
        report_error(context, "'%s' is used before it is declared.",
                     node->value == NULL ? "<unnamed>" : node->value);
        return SEM_TYPE_ERROR;
    }
    if (symbol->kind == SEM_SYMBOL_FUNCTION) {
        report_error(context, "mission '%s' must be called with parentheses when used as an expression.", symbol->name);
        return SEM_TYPE_ERROR;
    }
    if (!symbol->initialized) {
        report_error(context, "variable '%s' may be read before it is initialized.", symbol->name);
    }
    return symbol->type;
}

static SemanticType analyze_call(SemanticContext *context, const ASTNode *node)
{
    const ASTNode *callee;
    const ASTNode *arguments;
    SemanticSymbol *function;
    int i;

    if (node->child_count < 2) return SEM_TYPE_ERROR;
    callee = node->children[0];
    arguments = node->children[1];
    if (!node_is(callee, "Identifier") || callee->value == NULL) {
        report_error(context, "only a named mission can be called in this version.");
        return SEM_TYPE_ERROR;
    }
    function = find_symbol(context, callee->value);
    if (function == NULL) {
        report_error(context, "mission '%s' is not declared.", callee->value);
    } else if (function->kind != SEM_SYMBOL_FUNCTION) {
        report_error(context, "'%s' names a variable, not a mission.", callee->value);
        function = NULL;
    } else if ((size_t)arguments->child_count != function->parameter_count) {
        report_error(context, "mission '%s' expects %zu argument(s), but received %d.",
                     callee->value, function->parameter_count, arguments->child_count);
    }

    for (i = 0; arguments != NULL && i < arguments->child_count; ++i) {
        SemanticType actual = analyze_expression(context, arguments->children[i]);
        if (function != NULL && (size_t)i < function->parameter_count &&
            !can_assign(function->parameter_types[i], actual)) {
            report_error(context, "argument %d to mission '%s' has type %s; expected %s.",
                         i + 1, function->name, type_name(actual),
                         type_name(function->parameter_types[i]));
        }
    }
    return function == NULL ? SEM_TYPE_ERROR : function->type;
}

static SemanticType analyze_expression(SemanticContext *context, const ASTNode *node)
{
    SemanticType left;
    SemanticType right;
    if (node == NULL) return SEM_TYPE_ERROR;

    if (node_is(node, "Identifier")) return analyze_identifier(context, node);
    if (node_is(node, "NumberLiteral")) return SEM_TYPE_NUM;
    if (node_is(node, "DecimalLiteral")) return SEM_TYPE_DECIMAL;
    if (node_is(node, "TextLiteral")) return SEM_TYPE_TEXT;
    if (node_is(node, "BooleanLiteral")) return SEM_TYPE_BOOL;
    if (node_is(node, "Call")) return analyze_call(context, node);
    if (node_is(node, "Grouping")) {
        return node->child_count > 0 ? analyze_expression(context, node->children[0]) : SEM_TYPE_ERROR;
    }
    if (node_is(node, "Not") || node_is(node, "Negate")) {
        left = node->child_count > 0 ? analyze_expression(context, node->children[0]) : SEM_TYPE_ERROR;
        if (node_is(node, "Not")) {
            if (left == SEM_TYPE_BOOL || left == SEM_TYPE_ERROR) return left;
            report_error(context, "operator '!' requires a boolean value, not %s.", type_name(left));
            return SEM_TYPE_ERROR;
        }
        if (is_numeric(left) || left == SEM_TYPE_ERROR) return left;
        report_error(context, "unary '-' requires a numeric value, not %s.", type_name(left));
        return SEM_TYPE_ERROR;
    }

    if (node_is(node, "Assign")) {
        const ASTNode *target = node->child_count > 0 ? node->children[0] : NULL;
        SemanticSymbol *symbol;
        right = node->child_count > 1 ? analyze_expression(context, node->children[1]) : SEM_TYPE_ERROR;
        if (!node_is(target, "Identifier") || target->value == NULL) return SEM_TYPE_ERROR;
        symbol = find_symbol(context, target->value);
        if (symbol == NULL) {
            report_error(context, "cannot assign to '%s' because it is not declared.", target->value);
            return SEM_TYPE_ERROR;
        }
        if (symbol->kind != SEM_SYMBOL_VARIABLE) {
            report_error(context, "cannot assign to mission '%s'.", target->value);
            return SEM_TYPE_ERROR;
        }
        if (!can_assign(symbol->type, right)) {
            report_error(context, "cannot assign a %s value to '%s' of type %s.",
                         type_name(right), symbol->name, type_name(symbol->type));
        }
        symbol->initialized = 1;
        return symbol->type;
    }

    if (node->child_count < 2) return SEM_TYPE_ERROR;
    left = analyze_expression(context, node->children[0]);
    right = analyze_expression(context, node->children[1]);

    if (node_is(node, "Add")) {
        if (left == SEM_TYPE_TEXT && right == SEM_TYPE_TEXT) return SEM_TYPE_TEXT;
        if (is_numeric(left) && is_numeric(right)) return numeric_result(left, right);
        if (left != SEM_TYPE_ERROR && right != SEM_TYPE_ERROR) {
            report_error(context, "'+' requires two numbers or two text values; received %s and %s.",
                         type_name(left), type_name(right));
        }
        return SEM_TYPE_ERROR;
    }
    if (node_is(node, "Subtract") || node_is(node, "Multiply")) {
        if (is_numeric(left) && is_numeric(right)) return numeric_result(left, right);
        if (left != SEM_TYPE_ERROR && right != SEM_TYPE_ERROR) {
            report_error(context, "arithmetic operator requires numeric values; received %s and %s.",
                         type_name(left), type_name(right));
        }
        return SEM_TYPE_ERROR;
    }
    if (node_is(node, "Divide")) {
        if (is_numeric(left) && is_numeric(right)) return SEM_TYPE_DECIMAL;
        if (left != SEM_TYPE_ERROR && right != SEM_TYPE_ERROR) {
            report_error(context, "'/' requires numeric values; received %s and %s.",
                         type_name(left), type_name(right));
        }
        return SEM_TYPE_ERROR;
    }
    if (node_is(node, "Remainder")) {
        if (left == SEM_TYPE_NUM && right == SEM_TYPE_NUM) return SEM_TYPE_NUM;
        if (left != SEM_TYPE_ERROR && right != SEM_TYPE_ERROR) {
            report_error(context, "'%%' requires two num values; received %s and %s.",
                         type_name(left), type_name(right));
        }
        return SEM_TYPE_ERROR;
    }
    if (node_is(node, "And") || node_is(node, "Or")) {
        if (left == SEM_TYPE_BOOL && right == SEM_TYPE_BOOL) return SEM_TYPE_BOOL;
        if (left != SEM_TYPE_ERROR && right != SEM_TYPE_ERROR) {
            report_error(context, "logical operators require boolean values; received %s and %s.",
                         type_name(left), type_name(right));
        }
        return SEM_TYPE_ERROR;
    }
    if (node_is(node, "Equal") || node_is(node, "NotEqual")) {
        if ((is_numeric(left) && is_numeric(right)) || left == right) return SEM_TYPE_BOOL;
        if (left != SEM_TYPE_ERROR && right != SEM_TYPE_ERROR) {
            report_error(context, "equality operands have incompatible types %s and %s.",
                         type_name(left), type_name(right));
        }
        return SEM_TYPE_ERROR;
    }
    if (node_is(node, "Less") || node_is(node, "LessEqual") ||
        node_is(node, "Greater") || node_is(node, "GreaterEqual")) {
        if (is_numeric(left) && is_numeric(right)) return SEM_TYPE_BOOL;
        if (left != SEM_TYPE_ERROR && right != SEM_TYPE_ERROR) {
            report_error(context, "ordering comparisons require numeric values; received %s and %s.",
                         type_name(left), type_name(right));
        }
        return SEM_TYPE_ERROR;
    }
    return SEM_TYPE_ERROR;
}

static void analyze_declaration(SemanticContext *context, const ASTNode *node);

static void analyze_block(SemanticContext *context, const ASTNode *block)
{
    const ASTNode *statements;
    int i;
    scope_push(context);
    statements = block != NULL && block->child_count > 0 ? block->children[0] : NULL;
    for (i = 0; statements != NULL && i < statements->child_count; ++i) {
        analyze_declaration(context, statements->children[i]);
    }
    scope_pop(context);
}

static void analyze_mission(SemanticContext *context, const ASTNode *mission)
{
    const ASTNode *name = mission->child_count > 1 ? mission->children[1] : NULL;
    const ASTNode *parameters = mission->child_count > 2 ? mission->children[2] : NULL;
    const ASTNode *body = mission->child_count > 3 ? mission->children[3] : NULL;
    SemanticSymbol *function;
    size_t sends_before = context->current_function_sends;
    int i;

    if (!node_is(name, "Identifier") || name->value == NULL) return;
    function = find_local(context->global_scope, name->value);
    if (function == NULL || function->kind != SEM_SYMBOL_FUNCTION) return;

    context->current_function = function;
    context->current_function_sends = 0;
    scope_push(context);
    for (i = 0; parameters != NULL && i < parameters->child_count; ++i) {
        const ASTNode *parameter = parameters->children[i];
        const ASTNode *parameter_type = parameter != NULL && parameter->child_count > 0
            ? parameter->children[0] : NULL;
        const ASTNode *parameter_name = parameter != NULL && parameter->child_count > 1
            ? parameter->children[1] : NULL;
        if (node_is(parameter_name, "Identifier") && parameter_name->value != NULL) {
            add_symbol(context, context->scope, parameter_name->value,
                       SEM_SYMBOL_VARIABLE, type_from_node(parameter_type), 1);
        }
    }
    analyze_block(context, body);
    scope_pop(context);

    if (context->current_function_sends == 0) {
        report_error(context, "mission '%s' has no send statement for its declared %s result.",
                     function->name, type_name(function->type));
    }
    context->current_function_sends = sends_before;
    context->current_function = NULL;
}

static void analyze_statement(SemanticContext *context, const ASTNode *node)
{
    if (node_is(node, "Block")) {
        analyze_block(context, node);
    } else if (node_is(node, "VarDecl")) {
        analyze_declaration(context, node);
    } else if (node_is(node, "Assign")) {
        (void)analyze_expression(context, node);
    } else if (node_is(node, "Input")) {
        const ASTNode *target = node->child_count > 0 ? node->children[0] : NULL;
        SemanticSymbol *symbol = target != NULL && target->value != NULL
            ? find_symbol(context, target->value) : NULL;
        if (symbol == NULL) {
            report_error(context, "input target '%s' is not declared.",
                         target == NULL || target->value == NULL ? "<unnamed>" : target->value);
        } else if (symbol->kind != SEM_SYMBOL_VARIABLE) {
            report_error(context, "input target '%s' names a mission, not a variable.", symbol->name);
        } else {
            symbol->initialized = 1;
        }
    } else if (node_is(node, "Output")) {
        if (node->child_count > 0) (void)analyze_expression(context, node->children[0]);
    } else if (node_is(node, "Whenever") || node_is(node, "WheneverOtherwise")) {
        SemanticType condition = node->child_count > 0
            ? analyze_expression(context, node->children[0]) : SEM_TYPE_ERROR;
        int i;
        if (condition != SEM_TYPE_BOOL && condition != SEM_TYPE_ERROR) {
            report_error(context, "whenever condition must be boolean, not %s.", type_name(condition));
        }
        for (i = 1; i < node->child_count; ++i) analyze_statement(context, node->children[i]);
    } else if (node_is(node, "Repeat")) {
        SemanticType condition = node->child_count > 0
            ? analyze_expression(context, node->children[0]) : SEM_TYPE_ERROR;
        if (condition != SEM_TYPE_BOOL && condition != SEM_TYPE_ERROR) {
            report_error(context, "repeat condition must be boolean, not %s.", type_name(condition));
        }
        if (node->child_count > 1) analyze_statement(context, node->children[1]);
    } else if (node_is(node, "Send")) {
        SemanticType value = node->child_count > 0
            ? analyze_expression(context, node->children[0]) : SEM_TYPE_ERROR;
        if (context->current_function == NULL) {
            report_error(context, "send may only be used inside a mission.");
        } else {
            ++context->current_function_sends;
            if (node->child_count == 0) {
                report_error(context, "mission '%s' must send a %s value.",
                             context->current_function->name,
                             type_name(context->current_function->type));
            } else if (!can_assign(context->current_function->type, value)) {
                report_error(context, "mission '%s' returns %s but its declared result type is %s.",
                             context->current_function->name, type_name(value),
                             type_name(context->current_function->type));
            }
        }
    } else if (node_is(node, "ExprStmt")) {
        if (node->child_count > 0) (void)analyze_expression(context, node->children[0]);
    } else {
        report_error(context, "internal analyzer error: unrecognized node '%s'.", node->type);
    }
}

static void analyze_declaration(SemanticContext *context, const ASTNode *node)
{
    if (node_is(node, "MissionDecl")) {
        analyze_mission(context, node);
    } else if (node_is(node, "VarDecl")) {
        const ASTNode *type_node = node->child_count > 0 ? node->children[0] : NULL;
        const ASTNode *name = node->child_count > 1 ? node->children[1] : NULL;
        SemanticType type = type_from_node(type_node);
        SemanticSymbol *symbol;
        if (!node_is(name, "Identifier") || name->value == NULL) return;
        symbol = add_symbol(context, context->scope, name->value,
                            SEM_SYMBOL_VARIABLE, type, 0);
        if (node->child_count > 2) {
            SemanticType initializer = analyze_expression(context, node->children[2]);
            if (!can_assign(type, initializer)) {
                report_error(context, "cannot initialize %s variable '%s' with a %s value.",
                             type_name(type), name->value, type_name(initializer));
            }
            if (symbol != NULL) symbol->initialized = 1;
        }
    } else {
        analyze_statement(context, node);
    }
}

int semantic_analyze(const ASTNode *program)
{
    SemanticContext context;
    const ASTNode *declarations;
    int i;
    memset(&context, 0, sizeof(context));
    if (!node_is(program, "Program") || program->child_count == 0) {
        fputs("SEMANTIC ERROR: parser did not provide a program AST.\n", stderr);
        return 1;
    }
    declarations = program->children[0];
    context.global_scope = (Scope *)calloc(1, sizeof(Scope));
    if (context.global_scope == NULL) {
        fprintf(stderr, "Out of memory during semantic analysis.\n");
        return 1;
    }
    context.scope = context.global_scope;

    register_missions(&context, declarations);
    for (i = 0; declarations != NULL && i < declarations->child_count; ++i) {
        analyze_declaration(&context, declarations->children[i]);
    }

    if (context.error_count == 0) {
        puts("Semantic analysis: PASS");
    } else {
        printf("Semantic analysis: FAILED (%zu error(s))\n", context.error_count);
    }
    scope_pop(&context);
    return context.error_count == 0 ? 0 : 1;
}
