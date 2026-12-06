#ifndef IPAR_RUNTIME_H
#define IPAR_RUNTIME_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Print functions (without trailing newline)
void print_string(const char* s);
void print_int(int64_t v);
void print_bool(int64_t b);
void print_float(double f);
void print_char(int64_t c);

// Println functions (with trailing newline)
void println_string(const char* s);
void println_int(int64_t v);
void println_bool(int64_t b);
void println_float(double f);
void println_char(int64_t c);
void println_newline(void);

// String helpers
const char* ipar_str_concat(const char* a, const char* b);
int64_t ipar_str_eq(const char* a, const char* b);

// Input & utility
const char* ipar_input(void);
void ipar_exit(int32_t code);

#ifdef __cplusplus
}
#endif

#endif // IPAR_RUNTIME_H
