#include "s21_decimal.h"

static void _handle_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  arithmetics_status status = OK;
  set_all_bits(result, 0);
  set_sign(result, 0);
  set_pow(result, 0);

  int sign_1 = get_sign(&value_1);
  int sign_2 = get_sign(&value_2);
  set_sign(&value_1, 0);
  set_sign(&value_2, 0);

  normalize_pow(&value_1, &value_2, 1);
  int result_pow = get_pow(&value_1);
  set_pow(&value_1, 0);
  set_pow(&value_2, 0);

  if (sign_1 == sign_2) {
    _handle_add(value_1, value_2, result);
    set_sign(result, sign_1);
  }
  if (sign_1 == 0 && sign_2 == 1) {
    s21_sub(value_1, value_2, result);
  }
  if (sign_1 == 1 && sign_2 == 0) {
    s21_sub(value_2, value_1, result);
  }

  if (s21_is_zero(*result)) {
    set_sign(result, 0);
    result_pow = 0;
  }
  set_pow(result, result_pow);
  status = check_overflow(*result);
  if (get_sign(result) == 1 && status == 1) status = 2;

  return status;
}

static void _handle_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int bit_1;
  int bit_2;
  int bit_result = 0;
  int t = 0;

  for (int i = 0; i < S21_DECIMAL_VALUE_SIZE || t > 0; i++) {
    bit_1 = get_bit(&value_1, i);
    bit_2 = get_bit(&value_2, i);
    bit_result = t ^ (bit_1 ^ bit_2);
    t = ((bit_1 ^ bit_2) & t) | (bit_1 & bit_2);
    set_bit(result, bit_result, i);
  }
}