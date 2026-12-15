#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Constant {
    char *name;
    char *value;
    struct Constant *next;
} Constant;

typedef struct {
    Constant *constants;
} Optimizer;

static char *copy_text(const char *text)
{
    size_t length = strlen(text) + 1;
    char *copy = (char *)malloc(length);
    if (copy != NULL) memcpy(copy, text, length);
    return copy;
}

static void remove_constant(Optimizer *optimizer, const char *name)
{
    Constant **link = &optimizer->constants;
    while (*link != NULL) {
        Constant *entry = *link;
        if (strcmp(entry->name, name) == 0) {
            *link = entry->next;
            free(entry->name);
            free(entry->value);
            free(entry);
            return;
        }
        link = &entry->next;
    }
}

static void clear_constants(Optimizer *optimizer)
{
    while (optimizer->constants != NULL) {
        Constant *entry = optimizer->constants;
        optimizer->constants = entry->next;
        free(entry->name);
        free(entry->value);
        free(entry);
    }
}

static void set_constant(Optimizer *optimizer, const char *name, const char *value)
{
    Constant *entry;
    char *value_copy;
    for (entry = optimizer->constants; entry != NULL; entry = entry->next) {
        if (strcmp(entry->name, name) == 0) {
            value_copy = copy_text(value);
            if (value_copy == NULL) return;
            free(entry->value);
            entry->value = value_copy;
            return;
        }
    }
    entry = (Constant *)calloc(1, sizeof(Constant));
    if (entry == NULL) return;
    entry->name = copy_text(name);
    entry->value = copy_text(value);
    if (entry->name == NULL || entry->value == NULL) {
        free(entry->name);
        free(entry->value);
        free(entry);
        return;
    }
    entry->next = optimizer->constants;
    optimizer->constants = entry;
}

static const char *constant_value(const Optimizer *optimizer, const char *name)
{
    const Constant *entry;
    for (entry = optimizer->constants; entry != NULL; entry = entry->next) {
        if (strcmp(entry->name, name) == 0) return entry->value;
    }
    return NULL;
}

static char *trim(char *text)
{
    char *end;
    while (isspace((unsigned char)*text)) ++text;
    end = text + strlen(text);
    while (end > text && isspace((unsigned char)end[-1])) --end;
    *end = '\0';
    return text;
}

static int starts_with(const char *text, const char *prefix)
{
    return strncmp(text, prefix, strlen(prefix)) == 0;
}

static int parse_number(const char *text, double *value)
{
    char *end;
    errno = 0;
    *value = strtod(text, &end);
    return text[0] != '\0' && *end == '\0' && errno != ERANGE;
}

static int is_constant(const char *text)
{
    double value;
    size_t length = strlen(text);
    return parse_number(text, &value) || strcmp(text, "true") == 0 ||
           strcmp(text, "false") == 0 ||
           (length >= 2 && text[0] == '"' && text[length - 1] == '"');
}

static int is_name(const char *text)
{
    const unsigned char *p = (const unsigned char *)text;
    if (!(*p == '_' || isalpha(*p))) return 0;
    for (++p; *p != '\0'; ++p) {
        if (!(*p == '_' || *p == '$' || isalnum(*p))) return 0;
    }
    return 1;
}

static void substitute_name(const Optimizer *optimizer, char *atom, size_t capacity)
{
    const char *value;
    char original[1024];
    if (!is_name(atom)) return;
    snprintf(original, sizeof(original), "%s", atom);
    value = constant_value(optimizer, original);
    if (value != NULL) snprintf(atom, capacity, "%s", value);
}

static int read_atom(const char **cursor, char *atom, size_t capacity)
{
    size_t length = 0;
    const char *p = *cursor;
    while (isspace((unsigned char)*p)) ++p;
    if (*p == '\0') {
        *cursor = p;
        return 0;
    }
    if (*p == '"') {
        atom[length++] = *p++;
        while (*p != '\0' && length + 1 < capacity) {
            if (*p == '\\' && p[1] != '\0') {
                atom[length++] = *p++;
                atom[length++] = *p++;
                continue;
            }
            atom[length++] = *p;
            if (*p++ == '"') break;
        }
    } else {
        while (*p != '\0' && !isspace((unsigned char)*p) && length + 1 < capacity) {
            atom[length++] = *p++;
        }
    }
    atom[length] = '\0';
    *cursor = p;
    return length > 0;
}

static int parse_binary(const char *expression, char *left, size_t left_size,
                        char *op, size_t op_size, char *right, size_t right_size)
{
    const char *cursor = expression;
    char extra[1024];
    if (!read_atom(&cursor, left, left_size) || !read_atom(&cursor, op, op_size) ||
        !read_atom(&cursor, right, right_size)) return 0;
    return !read_atom(&cursor, extra, sizeof(extra));
}

static int boolean_value(const char *text, int *value)
{
    if (strcmp(text, "true") == 0) { *value = 1; return 1; }
    if (strcmp(text, "false") == 0) { *value = 0; return 1; }
    return 0;
}

static int fold_binary(const char *left, const char *op, const char *right, char *result, size_t result_size)
{
    double a;
    double b;
    int bool_a;
    int bool_b;
    double folded;

    if (parse_number(left, &a) && parse_number(right, &b)) {
        if (strcmp(op, "+") == 0) folded = a + b;
        else if (strcmp(op, "-") == 0) folded = a - b;
        else if (strcmp(op, "*") == 0) folded = a * b;
        else if (strcmp(op, "/") == 0 && b != 0.0) folded = a / b;
        else if (strcmp(op, "%") == 0 && b != 0.0 && floor(a) == a && floor(b) == b) {
            long long ia = (long long)a;
            long long ib = (long long)b;
            snprintf(result, result_size, "%lld", ia % ib);
            return 1;
        }
        else if (strcmp(op, "==") == 0) { snprintf(result, result_size, "%s", a == b ? "true" : "false"); return 1; }
        else if (strcmp(op, "!=") == 0) { snprintf(result, result_size, "%s", a != b ? "true" : "false"); return 1; }
        else if (strcmp(op, "<") == 0) { snprintf(result, result_size, "%s", a < b ? "true" : "false"); return 1; }
        else if (strcmp(op, "<=") == 0) { snprintf(result, result_size, "%s", a <= b ? "true" : "false"); return 1; }
        else if (strcmp(op, ">") == 0) { snprintf(result, result_size, "%s", a > b ? "true" : "false"); return 1; }
        else if (strcmp(op, ">=") == 0) { snprintf(result, result_size, "%s", a >= b ? "true" : "false"); return 1; }
        else return 0;
        snprintf(result, result_size, "%.15g", folded);
        return 1;
    }
    if (boolean_value(left, &bool_a) && boolean_value(right, &bool_b)) {
        if (strcmp(op, "&&") == 0) snprintf(result, result_size, "%s", bool_a && bool_b ? "true" : "false");
        else if (strcmp(op, "||") == 0) snprintf(result, result_size, "%s", bool_a || bool_b ? "true" : "false");
        else if (strcmp(op, "==") == 0) snprintf(result, result_size, "%s", bool_a == bool_b ? "true" : "false");
        else if (strcmp(op, "!=") == 0) snprintf(result, result_size, "%s", bool_a != bool_b ? "true" : "false");
        else return 0;
        return 1;
    }
    if ((left[0] == '"' && right[0] == '"') &&
        (strcmp(op, "==") == 0 || strcmp(op, "!=") == 0)) {
        int equal = strcmp(left, right) == 0;
        snprintf(result, result_size, "%s", (strcmp(op, "==") == 0) == equal ? "true" : "false");
        return 1;
    }
    return 0;
}

static int simplify_algebra(const char *left, const char *op, const char *right, char *result, size_t result_size)
{
    double value;
    if (strcmp(op, "+") == 0 && parse_number(right, &value) && value == 0.0) {
        snprintf(result, result_size, "%s", left);
        return 1;
    }
    if (strcmp(op, "+") == 0 && parse_number(left, &value) && value == 0.0) {
        snprintf(result, result_size, "%s", right);
        return 1;
    }
    if (strcmp(op, "-") == 0 && parse_number(right, &value) && value == 0.0) {
        snprintf(result, result_size, "%s", left);
        return 1;
    }
    if (strcmp(op, "*") == 0 && parse_number(right, &value) && value == 1.0) {
        snprintf(result, result_size, "%s", left);
        return 1;
    }
    if (strcmp(op, "*") == 0 && parse_number(left, &value) && value == 1.0) {
        snprintf(result, result_size, "%s", right);
        return 1;
    }
    if (strcmp(op, "/") == 0 && parse_number(right, &value) && value == 1.0) {
        snprintf(result, result_size, "%s", left);
        return 1;
    }
    if (strcmp(op, "*") == 0 && ((parse_number(left, &value) && value == 0.0) ||
                                  (parse_number(right, &value) && value == 0.0))) {
        snprintf(result, result_size, "0");
        return 1;
    }
    return 0;
}

static void output_line(FILE *output, const char *line)
{
    fputs(line, output);
    fputc('\n', output);
}

static void process_assignment(Optimizer *optimizer, FILE *output, char *line)
{
    char *equals = strstr(line, " = ");
    char *target;
    char *expression;
    char left[1024];
    char op[32];
    char right[1024];
    char folded[1024];
    char operand[1024];

    if (equals == NULL) {
        output_line(output, line);
        return;
    }
    *equals = '\0';
    target = trim(line);
    expression = trim(equals + 3);
    if (starts_with(expression, "call ")) {
        remove_constant(optimizer, target);
        fprintf(output, "%s = %s\n", target, expression);
        clear_constants(optimizer);
        return;
    }
    if (parse_binary(expression, left, sizeof(left), op, sizeof(op), right, sizeof(right))) {
        substitute_name(optimizer, left, sizeof(left));
        substitute_name(optimizer, right, sizeof(right));
        if (fold_binary(left, op, right, folded, sizeof(folded)) ||
            simplify_algebra(left, op, right, folded, sizeof(folded))) {
            fprintf(output, "%s = %s\n", target, folded);
            set_constant(optimizer, target, folded);
        } else {
            fprintf(output, "%s = %s %s %s\n", target, left, op, right);
            remove_constant(optimizer, target);
        }
        return;
    }

    snprintf(operand, sizeof(operand), "%s", expression);
    if ((operand[0] == '!' || operand[0] == '-') && is_name(operand + 1)) {
        char inner[1024];
        snprintf(inner, sizeof(inner), "%s", operand + 1);
        substitute_name(optimizer, inner, sizeof(inner));
        if (operand[0] == '!' && (strcmp(inner, "true") == 0 || strcmp(inner, "false") == 0)) {
            snprintf(operand, sizeof(operand), "%s", strcmp(inner, "true") == 0 ? "false" : "true");
        } else if (operand[0] == '-' && parse_number(inner, &(double){0})) {
            double number;
            parse_number(inner, &number);
            snprintf(operand, sizeof(operand), "%.15g", -number);
        } else {
            char prefix = operand[0];
            memmove(operand + 1, inner, strlen(inner) + 1);
            operand[0] = prefix;
        }
    } else {
        substitute_name(optimizer, operand, sizeof(operand));
    }
    fprintf(output, "%s = %s\n", target, operand);
    if (is_constant(operand)) set_constant(optimizer, target, operand);
    else remove_constant(optimizer, target);
}

static void process_line(Optimizer *optimizer, FILE *output, char *line)
{
    char *text = trim(line);
    char name[1024];
    char operand[1024];
    char label[128];
    char *end;
    size_t length;

    if (*text == '\0' || *text == '#') {
        output_line(output, text);
        return;
    }
    if (starts_with(text, "function ") || starts_with(text, "end function ")) {
        clear_constants(optimizer);
        output_line(output, text);
        return;
    }
    length = strlen(text);
    if (text[0] == 'L' && length > 1 && text[length - 1] == ':') {
        clear_constants(optimizer);
        output_line(output, text);
        return;
    }
    if (starts_with(text, "var ") || starts_with(text, "paramdecl ")) {
        char type[128];
        const char *prefix = starts_with(text, "var ") ? "var " : "paramdecl ";
        if (sscanf(text + strlen(prefix), "%127s %1023s", type, name) == 2) remove_constant(optimizer, name);
        output_line(output, text);
        return;
    }
    if (starts_with(text, "ifFalse ")) {
        char condition[1024];
        if (sscanf(text + 8, "%1023s goto %127s", condition, label) == 2) {
            int boolean;
            substitute_name(optimizer, condition, sizeof(condition));
            if (boolean_value(condition, &boolean)) {
                if (!boolean) {
                    fprintf(output, "goto %s\n", label);
                    clear_constants(optimizer);
                }
            } else {
                fprintf(output, "ifFalse %s goto %s\n", condition, label);
                clear_constants(optimizer);
            }
        } else output_line(output, text);
        return;
    }
    if (starts_with(text, "goto ")) {
        output_line(output, text);
        clear_constants(optimizer);
        return;
    }
    if (starts_with(text, "read ")) {
        snprintf(name, sizeof(name), "%s", trim(text + 5));
        remove_constant(optimizer, name);
        output_line(output, text);
        return;
    }
    if (starts_with(text, "param ") || starts_with(text, "print ") || starts_with(text, "return ")) {
        const char *prefix = starts_with(text, "param ") ? "param " :
                             (starts_with(text, "print ") ? "print " : "return ");
        const char *cursor = text + strlen(prefix);
        if (read_atom(&cursor, operand, sizeof(operand))) {
            substitute_name(optimizer, operand, sizeof(operand));
            fprintf(output, "%s%s\n", prefix, operand);
        } else output_line(output, text);
        return;
    }
    if (starts_with(text, "print") || starts_with(text, "return")) {
        output_line(output, text);
        return;
    }
    end = strstr(text, " = ");
    if (end != NULL) {
        process_assignment(optimizer, output, text);
        return;
    }
    output_line(output, text);
}

static int same_file_name(const char *left, const char *right)
{
    return _stricmp(left, right) == 0;
}

int main(int argc, char **argv)
{
    const char *input_name = argc > 1 ? argv[1] : "sample_input.ir";
    const char *output_name = argc > 2 ? argv[2] : "optimized.ir";
    FILE *input;
    FILE *output;
    Optimizer optimizer = { NULL };
    char line[4096];
    int line_number = 0;

    if (argc > 3) {
        fprintf(stderr, "Usage: %s [input.ir [output.ir]]\n", argv[0]);
        return 2;
    }
    if (same_file_name(input_name, output_name)) {
        fprintf(stderr, "Input and output files must be different.\n");
        return 2;
    }
    input = fopen(input_name, "r");
    if (input == NULL) {
        fprintf(stderr, "Cannot open input IR file '%s'.\n", input_name);
        return 1;
    }
    output = fopen(output_name, "w");
    if (output == NULL) {
        fprintf(stderr, "Cannot create output IR file '%s'.\n", output_name);
        fclose(input);
        return 1;
    }

    while (fgets(line, sizeof(line), input) != NULL) {
        ++line_number;
        if (strchr(line, '\n') == NULL && !feof(input)) {
            fprintf(stderr, "IR line %d is too long to process.\n", line_number);
            clear_constants(&optimizer);
            fclose(input);
            fclose(output);
            return 1;
        }
        process_line(&optimizer, output, line);
    }
    clear_constants(&optimizer);
    if (ferror(input) || ferror(output)) {
        fprintf(stderr, "An error occurred while reading or writing IR.\n");
        fclose(input);
        fclose(output);
        return 1;
    }
    fclose(input);
    fclose(output);
    printf("Optimized intermediate code written to %s\n", output_name);
    return 0;
}
