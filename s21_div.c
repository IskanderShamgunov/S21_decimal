#include "s21_decimal.h"

static void handle_div_ext(s21_decimal_ext value_1_ext, int *pow, s21_decimal value_2, s21_decimal_ext *result_ext);
static void _invert_bits_ext(s21_decimal_ext *value, int highest_index);
static void _handle_sub_ext(s21_decimal_ext value_1, s21_decimal_ext value_2, s21_decimal_ext *result);
static int _get_highest_bit_ext(s21_decimal_ext value);

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  set_all_bits(result, 0);
  set_sign(result, 0);
  set_pow(result, 0);
  arithmetics_status status = OK;
  if (s21_is_zero(value_2)) status = ZERO_DENOMINATOR;
  if (status == OK) {
    int sign_1 = get_sign(&value_1);
    int sign_2 = get_sign(&value_2);
    int result_sign = sign_1 ^ sign_2;
    set_sign(&value_1, 0);
    set_sign(&value_2, 0);

    decrease_pow(&value_2, 28, 0);
    int pow_1 = get_pow(&value_1);
    int pow_2 = get_pow(&value_2);
    set_pow(&value_1, 0);
    set_pow(&value_2, 0);
    int result_pow = pow_1 - pow_2;

    s21_decimal_ext value_1_ext = init_s21_decimal_ext();
    value_1_ext.decimals[0] = value_1;
    s21_decimal_ext result_ext = init_s21_decimal_ext();
    handle_div_ext(value_1_ext, &result_pow, value_2, &result_ext);
    *result = result_ext.decimals[0];

    set_pow(result, result_pow);
    decrease_pow(result, 28, 0);
    set_sign(result, result_sign);
  }

  return status;
}

static void handle_div_ext(s21_decimal_ext value_1_ext, int *pow, s21_decimal value_2, s21_decimal_ext *result_ext) {
  s21_decimal_ext buf_ext = init_s21_decimal_ext();
  s21_decimal_ext tmp_ext = init_s21_decimal_ext();
  s21_decimal_ext value_2_ext = init_s21_decimal_ext();
  value_2_ext.decimals[0] = value_2;
  s21_decimal ten = init_s21_decimal();
  ten.bits[0] = 10;
  int bit;
  while (_get_highest_bit_ext(value_1_ext) < S21_DECIMAL_EXT_MUL_SIZE_MAX - 1 &&
        (check_overflow_ext(value_1_ext) || !s21_is_zero(value_1_ext.decimals[0]))) {
    handle_mul_ext(value_1_ext, ten, &value_1_ext);
    (*pow)++;
  }
  for (int i = _get_highest_bit_ext(value_1_ext); i >= 0; i--) {
    s21_decimal_ext_shift_left(&buf_ext, 1);
    bit = get_bit_ext(&value_1_ext, i);
    set_bit_ext(&buf_ext, bit, 0);
    if (check_overflow_ext(buf_ext) ||
        s21_is_greater_or_equal(buf_ext.decimals[0], value_2)
      ) {
      set_bit_ext(result_ext, 1, i);
      tmp_ext = buf_ext;
      buf_ext = init_s21_decimal_ext();
      _handle_sub_ext(tmp_ext, value_2_ext, &buf_ext);
    }
  }
  while (*pow > 28 || check_overflow_ext(*result_ext)) {
    s21_decimal_ext_div10(result_ext);
    (*pow)--;
  }
}

static void _handle_sub_ext(s21_decimal_ext value_1, s21_decimal_ext value_2, s21_decimal_ext *result) {
  s21_decimal_ext one_ext = init_s21_decimal_ext();
  one_ext.decimals[0].bits[0] = 1;
  int highest_bit = _get_highest_bit_ext(value_1);
  _invert_bits_ext(&value_2, highest_bit);
  s21_add_ext(value_1, value_2, result);
  s21_add_ext(*result, one_ext, result);
  set_bit_ext(result, 0, highest_bit + 1);

}

static void _invert_bits_ext(s21_decimal_ext *value, int highest_index) {
  for (int i = 0; i <= highest_index; i++) {
    set_bit_ext(value, !get_bit_ext(value, i), i);
  }
}

static int _get_highest_bit_ext(s21_decimal_ext value) {
  int bit_index = 0;
  for (int i = S21_DECIMAL_EXT_SIZE - 1; i >= 0 && bit_index == 0; i--) {
    if (get_bit_ext(&value, i) == 1) bit_index = i;
  }
  return bit_index;
}
