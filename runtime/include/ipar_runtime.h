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
int64_t ipar_str_cmp(const char* a, const char* b);
int64_t ipar_str_len(const char* s);
int64_t ipar_str_char_at(const char* s, int64_t idx);
const char* ipar_substring(const char* s, int64_t start, int64_t length);
const char* ipar_int_to_string(int64_t v);
const char* ipar_float_to_string(double v);
const char* ipar_bool_to_string(int64_t b);
const char* ipar_char_to_string(int64_t c);
int64_t ipar_parse_int(const char* s);

// Dynamic array helpers
void* ipar_array_new(int64_t len);
int64_t ipar_array_len(void* arr);
int64_t ipar_array_get(void* arr, int64_t idx);
void ipar_array_set(void* arr, int64_t idx, int64_t val);
void ipar_array_push(void* arr, int64_t val);
double ipar_array_get_f64(void* arr, int64_t idx);
void ipar_array_set_f64(void* arr, int64_t idx, double val);
void ipar_array_push_f64(void* arr, double val);
void* ipar_array_get_ptr(void* arr, int64_t idx);
void ipar_array_set_ptr(void* arr, int64_t idx, void* val);
void ipar_array_push_ptr(void* arr, void* val);

// Struct helpers
void* ipar_struct_new(int64_t fieldCount);
int64_t ipar_struct_get(void* s, int64_t idx);
void ipar_struct_set(void* s, int64_t idx, int64_t val);
double ipar_struct_get_f64(void* s, int64_t idx);
void ipar_struct_set_f64(void* s, int64_t idx, double val);
void* ipar_struct_get_ptr(void* s, int64_t idx);
void ipar_struct_set_ptr(void* s, int64_t idx, void* val);

// Input & utility
const char* ipar_input(void);
void ipar_exit(int32_t code);
void ipar_panic(const char* msg);
void ipar_panic_code(const char* msg, int64_t code);
void ipar_assert(int64_t cond, const char* msg);

// File I/O helpers
const char* ipar_read_file(const char* path);
int64_t ipar_write_file(const char* path, const char* content);
int64_t ipar_file_exists(const char* path);

#ifdef __cplusplus
}
#endif

#endif // IPAR_RUNTIME_H
