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

static char s_input_buffer[4096];

const char* ipar_input(void) {
    if (fgets(s_input_buffer, sizeof(s_input_buffer), stdin)) {
        size_t len = strlen(s_input_buffer);
        if (len > 0 && s_input_buffer[len - 1] == '\n') {
            s_input_buffer[len - 1] = '\0';
        }
        return s_input_buffer;
    }
    return "";
}

void ipar_exit(int32_t code) {
    exit(code);
}
