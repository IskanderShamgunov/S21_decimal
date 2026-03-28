#include "s21_decimal.h"

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  set_all_bits(result, 0);
  set_sign(result, 0);
  set_pow(result, 0);
  
  arithmetics_status status = OK;
  int highest_index = 0;
  int bit_value;
  
  int sign_1 = get_sign(&value_1);
  int sign_2 = get_sign(&value_2);
  set_sign(&value_1, 0);
  set_sign(&value_2, 0);
  
  normalize_pow(&value_1, &value_2, 1);
  int result_pow = get_pow(&value_1);
  set_pow(&value_1, 0);
  set_pow(&value_2, 0);

  int value_1_gt_or_eq = s21_is_greater_or_equal(value_1, value_2);
  int result_sign = value_1_gt_or_eq ? sign_1 : !sign_2;

  s21_decimal *greater_abs_ptr = value_1_gt_or_eq ? &value_1 : &value_2;
  s21_decimal *less_abs_ptr = value_1_gt_or_eq ? &value_2 : &value_1;

  for (int i = S21_DECIMAL_VALUE_SIZE - 1; i >= 0 && highest_index == 0; i--) {
    bit_value = get_bit(greater_abs_ptr, i);
    if (bit_value) highest_index = i;
  }

  s21_decimal tmp = init_s21_decimal();
  tmp.bits[0] = 1;

  if (status == OK) {
    if (sign_1 == sign_2) invert_bits(less_abs_ptr, highest_index);
    status = s21_add(*greater_abs_ptr, *less_abs_ptr, result);
    if (sign_1 == sign_2) {
      s21_add(*result, tmp, result);
      status = OK;
    }
    set_bit(result, 0, highest_index + 1);
    result_sign = s21_is_zero(*result) ? 0 : result_sign;
    result_pow = s21_is_zero(*result) ? 0 : result_pow;
    set_sign(result, result_sign);
    set_pow(result, result_pow);
  }
  
  if (status == 1 && sign_1 == 1 && sign_2 == 0) status = 2;
  return status;
}
