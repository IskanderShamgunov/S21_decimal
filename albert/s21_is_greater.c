#include "s21_decimal.h"

int s21_is_greater(s21_decimal first, s21_decimal second) {
  // puts("s21_is_greater");
  if (get_pow(&first) != get_pow(&second)) {
    normalize_pow(&first, &second, 0);
  }
  int sign_1 = get_sign(&first);
  int sign_2 = get_sign(&second);
  int is_greater = 0;
  int bit_1 = 0;
  int bit_2 = 0;
  int end_loop_flag = 0;
  if (s21_is_zero(first) && s21_is_zero(second)) {
    is_greater = 0;
  } else if (s21_is_zero(first) && sign_2 == 0) {
    is_greater = 0;
  } else if (sign_1 == 1 && sign_2 == 0) {
    is_greater = 0;
  } else if (sign_1 == 0 && sign_2 == 1) {
    is_greater = 1;
  } else {
    is_greater = 0;
    for (int i = S21_DECIMAL_SIZE - 1; !end_loop_flag && i >= 0; --i) {
      bit_1 = get_bit(&first, i);
      bit_2 = get_bit(&second, i);
      if (bit_1 > bit_2) {
        is_greater = 1;
        end_loop_flag = 1;
      } else if (bit_1 < bit_2) {
        is_greater = 0;
        end_loop_flag = 1;
      }
    }
    if (sign_1 && sign_2) {
      is_greater = !is_greater;
    }
  }
  return is_greater;
}