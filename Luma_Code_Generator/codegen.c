#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 2048
#define MAX_VARS 512
#define FRAME_SIZE 8192

typedef struct { char name[128]; int offset; } Variable;
static Variable vars[MAX_VARS];
static int var_count = 0;
static int errors = 0;

static char *trim(char *s) {
    while (isspace((unsigned char)*s)) ++s;
    size_t n = strlen(s);
    while (n && isspace((unsigned char)s[n - 1])) s[--n] = '\0';
    return s;
}

static int valid_name(const char *s) {
    if (!s || !(isalpha((unsigned char)*s) || *s == '_' || *s == '$')) return 0;
    for (++s; *s; ++s)
        if (!(isalnum((unsigned char)*s) || *s == '_' || *s == '$')) return 0;
    return 1;
}

static int find_var(const char *name) {
    for (int i = 0; i < var_count; ++i)
        if (strcmp(vars[i].name, name) == 0) return i;
    return -1;
}

static int add_var(const char *name) {
    int found = find_var(name);
    if (found >= 0) return found;
    if (!valid_name(name) || var_count >= MAX_VARS) return -1;
    snprintf(vars[var_count].name, sizeof vars[var_count].name, "%s", name);
    vars[var_count].offset = 8 * (var_count + 1);
    return var_count++;
}

static int integer(const char *s, long long *out) {
    char *end;
    errno = 0;
    long long v = strtoll(s, &end, 10);
    if (errno || end == s || *end) return 0;
    *out = v;
    return 1;
}

static void collect_name(const char *s) {
    long long n;
    if (!integer(s, &n) && *s != '"' && *s != '\'') {
        if (add_var(s) < 0) { fprintf(stderr, "codegen: invalid or too many variables: %s\n", s); errors = 1; }
    }
}

static void load_operand(FILE *out, const char *operand) {
    long long n;
    if (integer(operand, &n)) fprintf(out, "    mov rax, %lld\n", n);
    else {
        int i = find_var(operand);
        if (i < 0) { fprintf(stderr, "codegen: unknown operand '%s'\n", operand); errors = 1; return; }
        fprintf(out, "    mov rax, QWORD PTR [rbp-%d]\n", vars[i].offset);
    }
}

static void store_name(FILE *out, const char *name) {
    int i = find_var(name);
    if (i < 0) { fprintf(stderr, "codegen: unknown destination '%s'\n", name); errors = 1; return; }
    fprintf(out, "    mov QWORD PTR [rbp-%d], rax\n", vars[i].offset);
}

static int is_operator(const char *s) {
    static const char *ops[] = { "+", "-", "*", "/", "%", "==", "!=", "<", "<=", ">", ">=", "&&", "||", NULL };
    for (int i = 0; ops[i]; ++i) if (!strcmp(s, ops[i])) return 1;
    return 0;
}

static void collect_source(const char *path) {
    FILE *in = fopen(path, "r");
    if (!in) { perror(path); errors = 1; return; }
    char line[MAX_LINE];
    while (fgets(line, sizeof line, in)) {
        char *s = trim(line), a[256], b[256], op[16], extra[16];
        if (!*s || *s == '#') continue;
        if (sscanf(s, "var %15s %255s", op, a) == 2) { collect_name(a); continue; }
        if (sscanf(s, "ifFalse %255s goto %255s", a, b) == 2) { collect_name(a); continue; }
        if (sscanf(s, "print %255s", a) == 1) { collect_name(a); continue; }
        char *eq = strchr(s, '=');
        if (eq) {
            *eq = '\0'; char *lhs = trim(s), *rhs = trim(eq + 1);
            collect_name(lhs);
            if (sscanf(rhs, "%255s %15s %255s %15s", a, op, b, extra) == 3 && is_operator(op)) {
                collect_name(a); collect_name(b);
            } else collect_name(rhs);
        }
    }
    fclose(in);
}

static int emit(const char *input, const char *output) {
    FILE *in = fopen(input, "r");
    if (!in) { perror(input); return 1; }
    FILE *out = fopen(output, "w");
    if (!out) { perror(output); fclose(in); return 1; }
    fprintf(out, ".intel_syntax noprefix\n.text\n.globl main\n.extern luma_print_num\n.extern luma_print_newline\n.extern luma_read_num\nmain:\n    push rbp\n    mov rbp, rsp\n    sub rsp, %d\n", FRAME_SIZE);
    char line[MAX_LINE]; int line_no = 0;
    while (fgets(line, sizeof line, in)) {
        ++line_no;
        char *s = trim(line), a[256], b[256], op[16], extra[16];
        if (!*s || *s == '#') continue;
        if (!strncmp(s, "var ", 4)) continue;
        if (!strncmp(s, "function ", 9) || !strncmp(s, "param ", 6) || !strncmp(s, "paramdecl ", 10) || !strncmp(s, "return", 6) || !strncmp(s, "end function", 12)) {
            fprintf(stderr, "codegen: line %d uses functions, which this first backend does not support yet\n", line_no); errors = 1; continue;
        }
        if (sscanf(s, "ifFalse %255s goto %255s", a, b) == 2) {
            load_operand(out, a); fprintf(out, "    cmp rax, 0\n    je %s\n", b); continue;
        }
        if (sscanf(s, "goto %255s", a) == 1) { fprintf(out, "    jmp %s\n", a); continue; }
        if (s[strlen(s) - 1] == ':' && valid_name((s[strlen(s) - 1] = '\0', s))) { fprintf(out, "%s:\n", s); continue; }
        if (!strncmp(s, "print", 5) && (s[5] == '\0' || isspace((unsigned char)s[5]))) {
            char *value = trim(s + 5);
            if (!*value) fprintf(out, "    call luma_print_newline\n");
            else if (*value == '"' || *value == '\'') { fprintf(stderr, "codegen: line %d prints text; this first backend supports numeric output only\n", line_no); errors = 1; }
            else { load_operand(out, value); fprintf(out, "    mov rcx, rax\n    call luma_print_num\n"); }
            continue;
        }
        if (!strncmp(s, "read ", 5)) {
            char *dest = trim(s + 5); int i = find_var(dest);
            if (i < 0) { fprintf(stderr, "codegen: line %d reads into unknown variable '%s'\n", line_no, dest); errors = 1; }
            else fprintf(out, "    lea rcx, [rbp-%d]\n    call luma_read_num\n", vars[i].offset);
            continue;
        }
        char *eq = strchr(s, '=');
        if (eq) {
            *eq = '\0'; char *lhs = trim(s), *rhs = trim(eq + 1);
            if (sscanf(rhs, "%255s %15s %255s %15s", a, op, b, extra) == 3 && is_operator(op)) {
                load_operand(out, a); fprintf(out, "    mov r10, rax\n"); load_operand(out, b); fprintf(out, "    mov rbx, rax\n    mov rax, r10\n");
                if (!strcmp(op, "+")) fprintf(out, "    add rax, rbx\n");
                else if (!strcmp(op, "-")) fprintf(out, "    sub rax, rbx\n");
                else if (!strcmp(op, "*")) fprintf(out, "    imul rax, rbx\n");
                else if (!strcmp(op, "/") || !strcmp(op, "%")) { fprintf(out, "    cqo\n    idiv rbx\n"); if (!strcmp(op, "%")) fprintf(out, "    mov rax, rdx\n"); }
                else if (!strcmp(op, "&&") || !strcmp(op, "||")) {
                    fprintf(out, "    cmp r10, 0\n    setne al\n    cmp rbx, 0\n    setne r11b\n    %s al, r11b\n    movzx rax, al\n", !strcmp(op, "&&") ? "and" : "or");
                } else fprintf(out, "    cmp rax, rbx\n    %s al\n    movzx rax, al\n", !strcmp(op,"==")?"sete":!strcmp(op,"!=")?"setne":!strcmp(op,"<")?"setl":!strcmp(op,"<=")?"setle":!strcmp(op,">")?"setg":"setge");
            } else if (*rhs == '"' || *rhs == '\'') {
                fprintf(stderr, "codegen: line %d assigns text; this first backend supports numeric values only\n", line_no); errors = 1; continue;
            } else load_operand(out, rhs);
            store_name(out, lhs); continue;
        }
        fprintf(stderr, "codegen: line %d has unsupported IR: %s\n", line_no, s); errors = 1;
    }
    fprintf(out, "    xor eax, eax\n    add rsp, %d\n    pop rbp\n    ret\n", FRAME_SIZE);
    fclose(in); fclose(out);
    return errors ? 1 : 0;
}

int main(int argc, char **argv) {
    const char *input = argc > 1 ? argv[1] : "sample_input.ir";
    const char *output = argc > 2 ? argv[2] : "program.s";
    collect_source(input);
    if (errors) return 1;
    if (emit(input, output)) return 1;
    printf("Generated x86-64 Windows assembly: %s\n", output);
    return 0;
}
