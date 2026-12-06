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

int64_t ipar_str_cmp(const char* a, const char* b) {
    if (!a) a = "";
    if (!b) b = "";
    int r = strcmp(a, b);
    return r < 0 ? -1 : (r > 0 ? 1 : 0);
}

int64_t ipar_str_len(const char* s) {
    return s ? (int64_t)strlen(s) : 0;
}

int64_t ipar_str_char_at(const char* s, int64_t idx) {
    int64_t slen = ipar_str_len(s);
    if (!s || idx < 0 || idx >= slen) {
        fprintf(stderr, "ipar panic: string index %lld out of bounds for length %lld\n",
                (long long)idx, (long long)slen);
        exit(1);
    }
    return (int64_t)(unsigned char)s[idx];
}

const char* ipar_substring(const char* s, int64_t start, int64_t length) {
    if (!s) s = "";
    int64_t slen = (int64_t)strlen(s);
    if (start < 0 || length < 0 || start > slen) {
        fprintf(stderr, "ipar panic: invalid substring range (start=%lld, len=%lld, str_len=%lld)\n",
                (long long)start, (long long)length, (long long)slen);
        exit(1);
    }
    if (start + length > slen) {
        length = slen - start;
    }
    char* out = (char*)malloc((size_t)length + 1);
    if (!out) {
        fprintf(stderr, "ipar runtime error: out of memory in ipar_substring\n");
        exit(1);
    }
    if (length > 0) {
        memcpy(out, s + start, (size_t)length);
    }
    out[length] = '\0';
    return out;
}

const char* ipar_int_to_string(int64_t v) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%lld", (long long)v);
    size_t n = strlen(buf);
    char* out = (char*)malloc(n + 1);
    if (!out) exit(1);
    memcpy(out, buf, n + 1);
    return out;
}

const char* ipar_float_to_string(double v) {
    char buf[64];
    snprintf(buf, sizeof(buf), "%g", v);
    size_t n = strlen(buf);
    char* out = (char*)malloc(n + 1);
    if (!out) exit(1);
    memcpy(out, buf, n + 1);
    return out;
}

const char* ipar_bool_to_string(int64_t b) {
    const char* lit = b ? "true" : "false";
    size_t n = strlen(lit);
    char* out = (char*)malloc(n + 1);
    if (!out) exit(1);
    memcpy(out, lit, n + 1);
    return out;
}

const char* ipar_char_to_string(int64_t c) {
    char* out = (char*)malloc(2);
    if (!out) exit(1);
    out[0] = (char)c;
    out[1] = '\0';
    return out;
}

int64_t ipar_parse_int(const char* s) {
    if (!s || s[0] == '\0') {
        fprintf(stderr, "ipar panic: parse_int() called on empty string\n");
        exit(1);
    }
    char* end = NULL;
    long long val = strtoll(s, &end, 10);
    if (end == s || *end != '\0') {
        fprintf(stderr, "ipar panic: parse_int() invalid integer '%s'\n", s);
        exit(1);
    }
    return (int64_t)val;
}

typedef struct {
    int64_t len;
    int64_t cap;
    int64_t* data;
} IparArray;

void* ipar_array_new(int64_t len) {
    if (len < 0) len = 0;
    IparArray* arr = (IparArray*)malloc(sizeof(IparArray));
    if (!arr) {
        fprintf(stderr, "ipar runtime error: out of memory in ipar_array_new\n");
        exit(1);
    }
    arr->len = len;
    arr->cap = len > 4 ? len : 4;
    arr->data = (int64_t*)calloc((size_t)arr->cap, sizeof(int64_t));
    if (!arr->data) {
        fprintf(stderr, "ipar runtime error: out of memory allocating array data\n");
        exit(1);
    }
    return arr;
}

int64_t ipar_array_len(void* raw) {
    IparArray* arr = (IparArray*)raw;
    return arr ? arr->len : 0;
}

static void ipar_array_check_bounds(const IparArray* arr, int64_t idx) {
    if (!arr || idx < 0 || idx >= arr->len) {
        int64_t len = arr ? arr->len : 0;
        fprintf(stderr, "ipar panic: array index %lld out of bounds for length %lld\n",
                (long long)idx, (long long)len);
        exit(1);
    }
}

int64_t ipar_array_get(void* raw, int64_t idx) {
    IparArray* arr = (IparArray*)raw;
    ipar_array_check_bounds(arr, idx);
    return arr->data[idx];
}

void ipar_array_set(void* raw, int64_t idx, int64_t val) {
    IparArray* arr = (IparArray*)raw;
    ipar_array_check_bounds(arr, idx);
    arr->data[idx] = val;
}

void ipar_array_push(void* raw, int64_t val) {
    IparArray* arr = (IparArray*)raw;
    if (!arr) {
        fprintf(stderr, "ipar panic: push on null array\n");
        exit(1);
    }
    if (arr->len >= arr->cap) {
        int64_t newCap = arr->cap > 0 ? arr->cap * 2 : 4;
        int64_t* next = (int64_t*)realloc(arr->data, (size_t)newCap * sizeof(int64_t));
        if (!next) {
            fprintf(stderr, "ipar runtime error: out of memory in ipar_array_push\n");
            exit(1);
        }
        arr->data = next;
        arr->cap = newCap;
    }
    arr->data[arr->len++] = val;
}

double ipar_array_get_f64(void* raw, int64_t idx) {
    int64_t bits = ipar_array_get(raw, idx);
    double out = 0.0;
    memcpy(&out, &bits, sizeof(double));
    return out;
}

void ipar_array_set_f64(void* raw, int64_t idx, double val) {
    int64_t bits = 0;
    memcpy(&bits, &val, sizeof(double));
    ipar_array_set(raw, idx, bits);
}

void ipar_array_push_f64(void* raw, double val) {
    int64_t bits = 0;
    memcpy(&bits, &val, sizeof(double));
    ipar_array_push(raw, bits);
}

void* ipar_array_get_ptr(void* raw, int64_t idx) {
    return (void*)(intptr_t)ipar_array_get(raw, idx);
}

void ipar_array_set_ptr(void* raw, int64_t idx, void* val) {
    ipar_array_set(raw, idx, (int64_t)(intptr_t)val);
}

void ipar_array_push_ptr(void* raw, void* val) {
    ipar_array_push(raw, (int64_t)(intptr_t)val);
}

void* ipar_struct_new(int64_t fieldCount) {
    if (fieldCount <= 0) fieldCount = 1;
    void* mem = calloc((size_t)fieldCount, sizeof(int64_t));
    if (!mem) {
        fprintf(stderr, "ipar runtime error: out of memory in ipar_struct_new\n");
        exit(1);
    }
    return mem;
}

int64_t ipar_struct_get(void* s, int64_t idx) {
    if (!s || idx < 0) {
        fprintf(stderr, "ipar panic: invalid struct field access\n");
        exit(1);
    }
    return ((int64_t*)s)[idx];
}

void ipar_struct_set(void* s, int64_t idx, int64_t val) {
    if (!s || idx < 0) {
        fprintf(stderr, "ipar panic: invalid struct field write\n");
        exit(1);
    }
    ((int64_t*)s)[idx] = val;
}

double ipar_struct_get_f64(void* s, int64_t idx) {
    int64_t bits = ipar_struct_get(s, idx);
    double out = 0.0;
    memcpy(&out, &bits, sizeof(double));
    return out;
}

void ipar_struct_set_f64(void* s, int64_t idx, double val) {
    int64_t bits = 0;
    memcpy(&bits, &val, sizeof(double));
    ipar_struct_set(s, idx, bits);
}

void* ipar_struct_get_ptr(void* s, int64_t idx) {
    return (void*)(intptr_t)ipar_struct_get(s, idx);
}

void ipar_struct_set_ptr(void* s, int64_t idx, void* val) {
    ipar_struct_set(s, idx, (int64_t)(intptr_t)val);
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

void ipar_panic(const char* msg) {
    fprintf(stderr, "ipar panic: %s\n", msg ? msg : "(null)");
    exit(1);
}

void ipar_panic_code(const char* msg, int64_t code) {
    fprintf(stderr, "ipar panic: %s\n", msg ? msg : "(null)");
    exit((int)code);
}

void ipar_assert(int64_t cond, const char* msg) {
    if (!cond) {
        fprintf(stderr, "ipar assertion failed: %s\n", msg ? msg : "(null)");
        exit(1);
    }
}

const char* ipar_read_file(const char* path) {
    if (!path) {
        fprintf(stderr, "ipar panic: read_file() received null path\n");
        exit(1);
    }
    FILE* f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "ipar panic: cannot open file '%s' for reading\n", path);
        exit(1);
    }
    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        fprintf(stderr, "ipar panic: failed to seek file '%s'\n", path);
        exit(1);
    }
    long sz = ftell(f);
    if (sz < 0) {
        fclose(f);
        fprintf(stderr, "ipar panic: failed to size file '%s'\n", path);
        exit(1);
    }
    rewind(f);

    char* buf = (char*)malloc((size_t)sz + 1);
    if (!buf) {
        fclose(f);
        fprintf(stderr, "ipar runtime error: out of memory in ipar_read_file\n");
        exit(1);
    }
    size_t n = fread(buf, 1, (size_t)sz, f);
    buf[n] = '\0';
    fclose(f);
    return buf;
}

int64_t ipar_write_file(const char* path, const char* content) {
    if (!path) return 0;
    if (!content) content = "";
    FILE* f = fopen(path, "wb");
    if (!f) return 0;
    size_t len = strlen(content);
    size_t written = fwrite(content, 1, len, f);
    int closed = fclose(f);
    return (written == len && closed == 0) ? 1 : 0;
}

int64_t ipar_file_exists(const char* path) {
    if (!path) return 0;
    FILE* f = fopen(path, "rb");
    if (!f) return 0;
    fclose(f);
    return 1;
}
