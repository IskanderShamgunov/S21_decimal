#include "tests.h"

// int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
START_TEST(test_s21_mul_normal) {
  int val1 = 3524;
  int val2 = 9452;

  s21_decimal decimal_1 = {};
  decimal_1.bits[0] = val1;

  s21_decimal decimal_2 = {};
  decimal_2.bits[0] = val2;

  int mul = val1 * val2;
  s21_decimal result = {};
  int status = s21_mul(decimal_1, decimal_2, &result);

  int test_result = result.bits[0] == mul &&
                    result.bits[1] == 0 &&
                    result.bits[2] == 0 &&
                    result.bits[3] == 0 &&
                    status == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_s21_mul_normal_big_values) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[0] = (int)0b00000000110101101011011010011010;
  decimal_1.bits[1] = (int)0b00010010100010101101100010011010;

  s21_decimal decimal_2 = {};
  decimal_2.bits[0] = (int)0b00000000000010101101100010011010;

  s21_decimal result = {};
  int status = s21_mul(decimal_1, decimal_2, &result);

  int test_result = result.bits[0] == (int)0b11001101001111111100100010100100 &&
                    result.bits[1] == (int)0b11000100010011000100010110111100 &&
                    result.bits[2] == (int)0b00000000000000001100100100011100 &&
                    result.bits[3] == 0 &&
                    status == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST


START_TEST(test_s21_mul_zero_value) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[0] = (int)0b00000000110101101011011010011010;
  decimal_1.bits[1] = (int)0b00010010100010101101100010011010;

  s21_decimal decimal_2 = {};

  s21_decimal result = {};
  int status = s21_mul(decimal_1, decimal_2, &result);

  int test_result = result.bits[0] == 0 &&
                    result.bits[1] == 0 &&
                    result.bits[2] == 0 &&
                    result.bits[3] == 0 &&
                    status == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_s21_mul_different_powers) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[0] = (int)0b00000000110101101011011010011010;
  decimal_1.bits[3] = 3 << 16;

  s21_decimal decimal_2 = {};
  decimal_2.bits[0] = (int)0b00001101011001011010101101111100;
  decimal_2.bits[3] = 5 << 16;

  s21_decimal result = {};
  int status = s21_mul(decimal_1, decimal_2, &result);

  int test_result = result.bits[0] == (int)0b10110000101110110101000010011000 &&
                    result.bits[1] == (int)0b00000000000010110011110010001011 &&
                    result.bits[2] == 0 &&
                    result.bits[3] == 8 << 16 &&
                    status == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_s21_mul_different_signs) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[0] = (int)0b00000000110101101011011010011010;

  s21_decimal decimal_2 = {};
  decimal_2.bits[0] = (int)0b00001101011001011010101101111100;
  decimal_2.bits[3] = 1 << 31;

  s21_decimal result = {};
  int status = s21_mul(decimal_1, decimal_2, &result);

  int test_result = result.bits[0] == (int)0b10110000101110110101000010011000 &&
                    result.bits[1] == (int)0b00000000000010110011110010001011 &&
                    result.bits[2] == 0 &&
                    result.bits[3] == 1 << 31 &&
                    status == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_s21_mul_too_big) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[0] = -1;
  decimal_1.bits[1] = -1;
  decimal_1.bits[2] = -1;

  s21_decimal decimal_2 = {};
  decimal_2.bits[0] = -1;
  decimal_2.bits[1] = -1;
  decimal_2.bits[2] = -1;

  s21_decimal result = {};
  int status = s21_mul(decimal_1, decimal_2, &result);

  ck_assert_int_eq(status, 1);
}
END_TEST

TCase *create_s21_mul_tcase(void) {
  TCase *tc_mul = tcase_create("s21_mul_test");
  tcase_add_test(tc_mul, test_s21_mul_normal);
  tcase_add_test(tc_mul, test_s21_mul_normal_big_values);
  tcase_add_test(tc_mul, test_s21_mul_zero_value);
  tcase_add_test(tc_mul, test_s21_mul_different_powers);
  tcase_add_test(tc_mul, test_s21_mul_different_signs);
  tcase_add_test(tc_mul, test_s21_mul_too_big);
  return tc_mul;
}
