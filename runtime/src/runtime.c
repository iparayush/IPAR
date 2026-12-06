#include "ipar_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_string(const char* s) {
    if (s) {
        fputs(s, stdout);
        fflush(stdout);
    }
}

void print_int(int64_t v) {
    printf("%lld", (long long)v);
    fflush(stdout);
}

void print_bool(int64_t b) {
    fputs(b ? "true" : "false", stdout);
    fflush(stdout);
}

void print_float(double f) {
    printf("%g", f);
    fflush(stdout);
}

void print_char(int64_t c) {
    putchar((int)c);
    fflush(stdout);
}

void println_string(const char* s) {
    if (s) {
        puts(s);
    } else {
        putchar('\n');
    }
    fflush(stdout);
}

void println_int(int64_t v) {
    printf("%lld\n", (long long)v);
    fflush(stdout);
}

void println_bool(int64_t b) {
    puts(b ? "true" : "false");
    fflush(stdout);
}

void println_float(double f) {
    printf("%g\n", f);
    fflush(stdout);
}

void println_char(int64_t c) {
    putchar((int)c);
    putchar('\n');
    fflush(stdout);
}

void println_newline(void) {
    putchar('\n');
    fflush(stdout);
}

const char* ipar_str_concat(const char* a, const char* b) {
    if (!a) a = "";
    if (!b) b = "";
    size_t la = strlen(a);
    size_t lb = strlen(b);
    char* out = (char*)malloc(la + lb + 1);
    if (!out) {
        fprintf(stderr, "ipar runtime error: out of memory in ipar_str_concat\n");
        exit(1);
    }
    memcpy(out, a, la);
    memcpy(out + la, b, lb + 1);
    return out;
}

int64_t ipar_str_eq(const char* a, const char* b) {
    if (a == b) return 1;
    if (!a || !b) return 0;
    return strcmp(a, b) == 0 ? 1 : 0;
}

const char* ipar_input(void) {
    size_t cap = 128;
    size_t len = 0;
    char* buf = (char*)malloc(cap);
    if (!buf) {
        fprintf(stderr, "ipar runtime error: out of memory in ipar_input\n");
        exit(1);
    }

    int ch = 0;
    while ((ch = fgetc(stdin)) != EOF && ch != '\n') {
        if (len + 2 >= cap) {
            cap *= 2;
            char* next = (char*)realloc(buf, cap);
            if (!next) {
                free(buf);
                fprintf(stderr, "ipar runtime error: out of memory in ipar_input\n");
                exit(1);
            }
            buf = next;
        }
        buf[len++] = (char)ch;
    }

    if (len > 0 && buf[len - 1] == '\r') {
        len--;
    }
    buf[len] = '\0';
    return buf;
}

void ipar_exit(int32_t code) {
    exit(code);
}
