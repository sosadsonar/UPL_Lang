#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include "diag.h"

typedef struct { const char *code; int line; char *msg; } Error;
typedef struct { char *name; int type, scope, line; } Symbol;

static Error *errors;
static Symbol *symbols;
static int n_errors, n_symbols;

static void *grow(void *p, int n, size_t size) {
    p = realloc(p, (size_t)(n + 1) * size);
    if (!p) { perror("realloc"); exit(2); }
    return p;
}

void diag_error(const char *code, int line, const char *fmt, ...) {
    char msg[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(msg, sizeof msg, fmt, ap);
    va_end(ap);

    /* tránh lỗi lặp, vd: y = y + 1 với y chưa khai báo */
    for (int i = 0; i < n_errors; i++)
        if (errors[i].line == line && !strcmp(errors[i].code, code) && !strcmp(errors[i].msg, msg))
            return;

    errors = grow(errors, n_errors, sizeof *errors);
    errors[n_errors++] = (Error){code, line, strdup(msg)};

    if (line > 0) fprintf(stderr, "%s (dòng %d): %s\n", code, line, msg);
    else          fprintf(stderr, "%s: %s\n", code, msg);
}

int diag_count(void) { return n_errors; }

void diag_symbol(const char *name, int type, int scope, int line) {
    symbols = grow(symbols, n_symbols, sizeof *symbols);
    symbols[n_symbols++] = (Symbol){strdup(name), type, scope, line};
}

/* ------------------------------ JSON ------------------------------ */
/* Số byte của ký tự UTF-8 hợp lệ bắt đầu tại s, 0 nếu không hợp lệ */
static int utf8_len(const unsigned char *s) {
    int n = s[0] < 0x80 ? 1 : (s[0] >= 0xC2 && s[0] <= 0xDF) ? 2 :
            (s[0] & 0xF0) == 0xE0 ? 3 : (s[0] >= 0xF0 && s[0] <= 0xF4) ? 4 : 0;
    for (int i = 1; i < n; i++)
        if ((s[i] & 0xC0) != 0x80) return 0;
    return n;
}

static void json_string(FILE *out, const char *str) {
    const unsigned char *s = (const unsigned char *)str;
    fputc('"', out);
    while (*s) {
        int n = utf8_len(s);
        if (n == 0)                         { fputs("\xEF\xBF\xBD", out); n = 1; }   /* ký tự thay thế */
        else if (*s == '"' || *s == '\\')   fprintf(out, "\\%c", *s);
        else if (*s == '\n')                fputs("\\n", out);
        else if (*s == '\t')                fputs("\\t", out);
        else if (*s == '\r')                fputs("\\r", out);
        else if (*s < 32)                   fprintf(out, "\\u%04x", *s);
        else                                fwrite(s, 1, (size_t)n, out);
        s += n;
    }
    fputc('"', out);
}

/* Toán hạng TAC -> JSON: hằng số / bool giữ kiểu JSON, còn lại là chuỗi */
static void json_operand(FILE *out, const char *s) {
    if (!s) { fputs("null", out); return; }
    if (!strcmp(s, "true") || !strcmp(s, "false")) { fputs(s, out); return; }
    if (s[0] >= '0' && s[0] <= '9') {
        if (!strpbrk(s, ".eEfF")) { fprintf(out, "%d", atoi(s)); return; }
        double v = strtod(s, NULL);          /* bỏ hậu tố f/F */
        char buf[64];
        if (v < 1e15 && v == (double)(long long)v) { fprintf(out, "%.1f", v); return; }
        for (int p = 1; p <= 17; p++) {
            snprintf(buf, sizeof buf, "%.*g", p, v);
            if (strtod(buf, NULL) == v) break;
        }
        if (strchr(buf, 'n')) { json_string(out, s); return; }    /* inf */
        fputs(buf, out);
        if (!strpbrk(buf, ".e")) fputs(".0", out);
        return;
    }
    json_string(out, s);
}

void diag_write_log(FILE *out, const char *source, int have_symbols, int have_tac, Quad *tac) {
    fputs("{\n  \"source\": ", out);
    json_string(out, source);
    fprintf(out, ",\n  \"status\": \"%s\",\n", n_errors ? "failed" : "success");

    fputs("  \"errors\": [", out);
    for (int i = 0; i < n_errors; i++) {
        fprintf(out, "%s\n    {\"code\": \"%s\", \"line\": ", i ? "," : "", errors[i].code);
        if (errors[i].line > 0) fprintf(out, "%d", errors[i].line);
        else fputs("null", out);
        fputs(", \"message\": ", out);
        json_string(out, errors[i].msg);
        fputc('}', out);
    }
    fputs(n_errors ? "\n  ],\n" : "],\n", out);

    fputs("  \"symbols\": ", out);
    if (!have_symbols) fputs("null", out);
    else {
        fputc('[', out);
        for (int i = 0; i < n_symbols; i++) {
            fprintf(out, "%s\n    {\"id\": \"v%d\", \"name\": ", i ? "," : "", i + 1);
            json_string(out, symbols[i].name);
            fprintf(out, ", \"type\": \"%s\", \"scope\": \"S%d\", \"line\": %d}",
                    type_name(symbols[i].type), symbols[i].scope, symbols[i].line);
        }
        fputs(n_symbols ? "\n  ]" : "]", out);
    }

    fputs(",\n  \"tac\": ", out);
    if (!have_tac) fputs("null", out);
    else {
        fputc('[', out);
        for (Quad *q = tac; q; q = q->next) {
            fprintf(out, "%s\n    [\"%s\", ", q == tac ? "" : ",", tac_op_name(q));
            json_operand(out, q->arg1);
            fputs(", ", out);
            json_operand(out, q->arg2);
            fputs(", ", out);
            json_operand(out, q->result);
            fputc(']', out);
        }
        fputs(tac ? "\n  ]" : "]", out);
    }
    fputs("\n}\n", out);
}
