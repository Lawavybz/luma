#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 20000
#define LINE_SIZE 2048

typedef struct { char text[LINE_SIZE]; int removed; } Line;
static Line lines[MAX_LINES];
static int count;
static int removed_moves, removed_jumps, removed_nops;

static char *trim(char *s) {
    while (isspace((unsigned char)*s)) ++s;
    size_t n = strlen(s);
    while (n && isspace((unsigned char)s[n - 1])) s[--n] = '\0';
    return s;
}

static void strip_comment(char *s) {
    char quote = 0;
    for (; *s; ++s) {
        if (quote) { if (*s == quote) quote = 0; }
        else if (*s == '"' || *s == '\'') quote = *s;
        else if (*s == '#') { *s = '\0'; return; }
    }
}

static int equal_ci(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        ++a; ++b;
    }
    return *a == '\0' && *b == '\0';
}

static int is_blank_or_comment(const char *s) {
    while (isspace((unsigned char)*s)) ++s;
    return !*s || *s == '#';
}

static int is_label(const char *s, const char *label) {
    char copy[LINE_SIZE];
    snprintf(copy, sizeof copy, "%s", s);
    strip_comment(copy);
    char *p = trim(copy);
    size_t n = strlen(label);
    return strlen(p) == n + 1 && p[n] == ':' && !strncmp(p, label, n);
}

static int optimize_mov_self(char *line) {
    char work[LINE_SIZE];
    snprintf(work, sizeof work, "%s", line);
    strip_comment(work);
    char *p = trim(work);
    if (strlen(p) < 4 || tolower((unsigned char)p[0]) != 'm' || tolower((unsigned char)p[1]) != 'o' || tolower((unsigned char)p[2]) != 'v' || !isspace((unsigned char)p[3])) return 0;
    p = trim(p + 3);
    char *comma = strchr(p, ',');
    if (!comma) return 0;
    *comma = '\0';
    char *left = trim(p), *right = trim(comma + 1);
    return equal_ci(left, right);
}

static int read_lines(FILE *in) {
    char buf[LINE_SIZE];
    while (fgets(buf, sizeof buf, in)) {
        if (count >= MAX_LINES) { fputs("optimizer: too many assembly lines\n", stderr); return 0; }
        snprintf(lines[count++].text, LINE_SIZE, "%s", buf);
    }
    return !ferror(in);
}

static void optimize(void) {
    for (int i = 0; i < count; ++i) {
        char work[LINE_SIZE];
        snprintf(work, sizeof work, "%s", lines[i].text);
        strip_comment(work);
        char *p = trim(work);
        if (is_blank_or_comment(p)) continue;

        if (equal_ci(p, "nop")) {
            lines[i].removed = 1;
            ++removed_nops;
            continue;
        }
        if (optimize_mov_self(lines[i].text)) {
            lines[i].removed = 1;
            ++removed_moves;
            continue;
        }
        if (!strncmp(p, "jmp", 3) && isspace((unsigned char)p[3])) {
            char label[256];
            char *target = trim(p + 3);
            if (sscanf(target, "%255[^ #\r\n]", label) == 1) {
                int next = i + 1;
                while (next < count && is_blank_or_comment(lines[next].text)) ++next;
                if (next < count && is_label(lines[next].text, label)) {
                    lines[i].removed = 1;
                    ++removed_jumps;
                }
            }
        }
    }
}

int main(int argc, char **argv) {
    const char *input_path = argc > 1 ? argv[1] : "sample_input.s";
    const char *output_path = argc > 2 ? argv[2] : "optimized.s";
    FILE *input = fopen(input_path, "r");
    if (!input) { perror(input_path); return 1; }
    if (!read_lines(input)) { fclose(input); return 1; }
    fclose(input);
    optimize();

    FILE *output = fopen(output_path, "w");
    if (!output) { perror(output_path); return 1; }
    for (int i = 0; i < count; ++i)
        if (!lines[i].removed) fputs(lines[i].text, output);
    if (fclose(output) != 0) { perror(output_path); return 1; }

    printf("Optimized x86-64 assembly: %s\n", output_path);
    printf("Removed %d self-moves, %d jumps to the next label, and %d NOP instructions.\n",
           removed_moves, removed_jumps, removed_nops);
    return 0;
}
