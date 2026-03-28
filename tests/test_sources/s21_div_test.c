#include "tests.h"

// int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
START_TEST(test_s21_div_normal) {
  int val1 = 33308848;
  int val2 = 3524;

  s21_decimal decimal_1 = {};
  decimal_1.bits[0] = val1;

  s21_decimal decimal_2 = {};
  decimal_2.bits[0] = val2;

  int div = val1 / val2;
  s21_decimal result = {};
  int status = s21_div(decimal_1, decimal_2, &result);
  int test_result = result.bits[0] == div &&
                    result.bits[1] == 0 &&
                    result.bits[2] == 0 &&
                    result.bits[3] == 0 &&
                    status == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_s21_div_normal_big_values) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[0] = (int)0b11001101001111111100100010100100;
  decimal_1.bits[1] = (int)0b11000100010011000100010110111100;
  decimal_1.bits[2] = (int)0b00000000000000001100100100011100;

  s21_decimal decimal_2 = {};
  decimal_2.bits[0] = (int)0b00000000000010101101100010011010;

  s21_decimal result = {};
  int status = s21_div(decimal_1, decimal_2, &result);

  int test_result = result.bits[0] == (int)0b00000000110101101011011010011010 &&
                    result.bits[1] == (int)0b00010010100010101101100010011010 &&
                    result.bits[2] == 0 &&
                    result.bits[3] == 0 &&
                    status == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST


START_TEST(test_s21_div_zero_value) {
  s21_decimal decimal_1 = {};
  
  s21_decimal decimal_2 = {};
  decimal_2.bits[0] = (int)0b00000000110101101011011010011010;
  decimal_2.bits[1] = (int)0b00010010100010101101100010011010;

  s21_decimal result = {};
  int status = s21_div(decimal_1, decimal_2, &result);

  int test_result = result.bits[0] == 0 &&
                    result.bits[1] == 0 &&
                    result.bits[2] == 0 &&
                    result.bits[3] == 0 &&
                    status == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_s21_div_zero_divider) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[0] = (int)0b00000000110101101011011010011010;
  decimal_1.bits[1] = (int)0b00010010100010101101100010011010;
  
  s21_decimal decimal_2 = {};

  s21_decimal result = {};
  int status = s21_div(decimal_1, decimal_2, &result);

  ck_assert_int_eq(status, 3);
}
END_TEST

START_TEST(test_s21_div_different_powers) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[0] = (int)0b00000000110101101011011010011010;
  decimal_1.bits[3] = 3 << 16;

  s21_decimal decimal_2 = {};
  decimal_2.bits[0] = (int)0b00001101011001011010101101111100;
  decimal_2.bits[3] = 5 << 16;

  s21_decimal result = {};
  int status = s21_div(decimal_1, decimal_2, &result);
  int test_result = result.bits[0] == (int)0b00111100101101011111111010011110 &&
                    result.bits[1] == (int)0b01001101110101101100110110011111 &&
                    result.bits[2] == (int)0b11001010010010010101101010101101 &&
                    result.bits[3] == 28 << 16 &&
                    status == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_s21_div_different_signs) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[0] = (int)0b10110000101110110101000010011000;
  decimal_1.bits[1] = (int)0b00000000000010110011110010001011;

  s21_decimal decimal_2 = {};
  decimal_2.bits[0] = (int)0b00001101011001011010101101111100;
  decimal_2.bits[3] = 1 << 31;

  s21_decimal result = {};
  int status = s21_div(decimal_1, decimal_2, &result);

  int test_result = result.bits[0] == (int)0b00000000110101101011011010011010 &&
                    result.bits[1] == 0 &&
                    result.bits[2] == 0 &&
                    result.bits[3] == 1 << 31 &&
                    status == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

TCase *create_s21_div_tcase(void) {
  TCase *tc_div = tcase_create("s21_div_test");
  tcase_add_test(tc_div, test_s21_div_normal);
  tcase_add_test(tc_div, test_s21_div_normal_big_values);
  tcase_add_test(tc_div, test_s21_div_zero_value);
  tcase_add_test(tc_div, test_s21_div_zero_divider);
  tcase_add_test(tc_div, test_s21_div_different_powers);
  tcase_add_test(tc_div, test_s21_div_different_signs);
  return tc_div;
}
