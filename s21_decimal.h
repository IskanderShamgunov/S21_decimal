#ifndef S21_DECIMAL
#define S21_DECIMAL

#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include <math.h>

// bits[0], bits[1], и bits[2] содержат младшие, средние и старшие 32 бита
// 96-разрядного целого числа соответственно.

// bits[3] содержит коэффициент масштабирования и знак и состоит из следующих частей:
// Биты от 0 до 15, младшее слово, не используются и равны нулю.
// Биты с 16 по 23 содержат показатель степени от 0 до 28, который указывает степень 10 для разделения целого числа.
// Биты с 24 по 30 не используются и равны нулю.
// Бит 31 содержит знак; 0 означает положительный, а 1 означает отрицательный.
#define S21_DECIMAL_SIZE 128
#define S21_DECIMAL_SIGN_POS 127
#define S21_DECIMAL_POW_POS_START 112
#define S21_DECIMAL_VALUE_SIZE 96
#define S21_DECIMAL_EXT_SIZE 256
#define S21_DECIMAL_EXT_MUL_SIZE_MAX (S21_DECIMAL_VALUE_SIZE * 2)
#define BYTE_SIZE 8

typedef struct {
  int bits[4];
} s21_decimal;

typedef struct {
  s21_decimal decimals[2];
} s21_decimal_ext;

typedef enum {
  OK,
  TOO_BIG,
  TOO_SMALL,
  ZERO_DENOMINATOR
} arithmetics_status;

// initialize
s21_decimal init_s21_decimal(void);
s21_decimal_ext init_s21_decimal_ext(void);

// binary
int get_bit(const s21_decimal *value, int index_bit);
void set_bit(s21_decimal *value, int bit_value, int index_bit);
int get_sign(const s21_decimal *value);
void set_sign(s21_decimal *value, int sign_value);
int get_pow(const s21_decimal *value);
void set_pow(s21_decimal *value, int pow_value);
void set_all_bits(s21_decimal *value, int bits_value);
void invert_bits(s21_decimal *value, int highest_index);
void s21_decimal_shift_right(s21_decimal *value, int shift);
void s21_decimal_shift_left(s21_decimal *value, int shift);

// extended type binary
int get_bit_ext(const s21_decimal_ext *value, int bit_index);
void set_bit_ext(s21_decimal_ext *value, int bit_value, int bit_index);
void s21_decimal_ext_shift_left(s21_decimal_ext *value, int shift);

// checks
int s21_is_zero(s21_decimal value);
arithmetics_status check_overflow(s21_decimal value);
arithmetics_status check_overflow_ext(s21_decimal_ext value);

// operations on powers
void normalize_pow(s21_decimal *value_1, s21_decimal *value_2, int forced);
int get_remainder(s21_decimal value, int divider);
void increase_pow(s21_decimal *value, int scale);
void decrease_pow(s21_decimal *value, int scale, int forced);

// arithmetics helpers
void s21_add_ext(s21_decimal_ext value_1, s21_decimal_ext value_2, s21_decimal_ext *result);
s21_decimal handle_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
void handle_mul_ext(s21_decimal_ext value_1_ext, s21_decimal value_2, s21_decimal_ext *result_ext);
int s21_decimal_ext_div10(s21_decimal_ext *value);

// comparison operations
int s21_is_less(s21_decimal first, s21_decimal second);
int s21_is_less_or_equal(s21_decimal first, s21_decimal second);
int s21_is_greater(s21_decimal first, s21_decimal second);
int s21_is_greater_or_equal(s21_decimal first, s21_decimal second);
int s21_is_equal(s21_decimal first, s21_decimal second);
int s21_is_not_equal(s21_decimal first, s21_decimal second);

// arithmetics operations
int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

#endif