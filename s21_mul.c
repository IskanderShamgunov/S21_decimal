#include "s21_decimal.h"

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  set_all_bits(result, 0);
  set_sign(result, 0);
  set_pow(result, 0);
  arithmetics_status status = OK;

  int result_sign = get_sign(&value_1) ^ get_sign(&value_2);
  set_sign(&value_1, 0);
  set_sign(&value_2, 0);
  int result_pow = get_pow(&value_1) + get_pow(&value_2);
  set_pow(&value_1, 0);
  set_pow(&value_2, 0);

  s21_decimal_ext result_ext = init_s21_decimal_ext();
  s21_decimal_ext value_1_ext = init_s21_decimal_ext();
  value_1_ext.decimals[0] = value_1;
  handle_mul_ext(value_1_ext, value_2, &result_ext);

  int remainder = 0;
  while (((status = check_overflow_ext(result_ext)) != OK && result_pow > 0) || result_pow > 28) {
    remainder = s21_decimal_ext_div10(&result_ext);
    result_pow--;
  }

  if (remainder >= 5 && status == OK) {
    s21_decimal_ext one = init_s21_decimal_ext();
    one.decimals[0].bits[0] = 1;
    s21_add_ext(result_ext, one, &result_ext);
  }

  if (status == OK) {
    *result = result_ext.decimals[0];
    set_pow(result, s21_is_zero(*result) ? 0 : result_pow);
    set_sign(result, s21_is_zero(*result) ? 0 : result_sign);
  }
  return status;
}
