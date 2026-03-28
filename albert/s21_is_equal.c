#include "s21_decimal.h"

int s21_is_equal(s21_decimal first, s21_decimal second) {
  // puts("s21_is_equal");
  if (get_pow(&first) != get_pow(&second)) {
    normalize_pow(&first, &second, 0);
  }
  int sign_1 = get_sign(&first);
  int sign_2 = get_sign(&second);
  int both_zero = s21_is_zero(first) && s21_is_zero(second);
  int is_equal = (sign_1 == sign_2) || both_zero;
  int bit_1 = 0;
  int bit_2 = 0;

  
  for (int i = S21_DECIMAL_SIZE - 1; i >= 0 && is_equal == 1 && both_zero == 0; --i) {
    bit_1 = get_bit(&first, i);
    bit_2 = get_bit(&second, i);
    if (bit_1 != bit_2) {
      is_equal = 0;
    }
  }

  return is_equal;
}