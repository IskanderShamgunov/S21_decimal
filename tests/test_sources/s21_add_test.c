#include "tests.h"

// int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
START_TEST(test_s21_add_default) {
  int val1 = 3524;
  int val2 = 9452;

  s21_decimal decimal_1 = {};
  decimal_1.bits[0] = val1;

  s21_decimal decimal_2 = {};
  decimal_2.bits[0] = val2;

  int sum = val1 + val2;
  s21_decimal result = {};
  int status = s21_add(decimal_1, decimal_2, &result);

  int test_result = result.bits[0] == sum &&
                    result.bits[1] == 0 &&
                    result.bits[2] == 0 &&
                    result.bits[3] == 0 &&
                    status == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_s21_add_rounding_down) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[0] = -1 - 1;
  decimal_1.bits[1] = -1;
  decimal_1.bits[2] = -1;

  s21_decimal decimal_2 = {};
  decimal_2.bits[0] = 4;
  decimal_2.bits[3] = 1 << 16;

  s21_decimal result = {};
  int status = s21_add(decimal_1, decimal_2, &result);

  int test_result = result.bits[0] == -1 - 1 &&
                    result.bits[1] == -1 &&
                    result.bits[2] == -1 &&
                    result.bits[3] == 0 &&
                    status == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_s21_add_rounding_up) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[0] = -1 - 1;
  decimal_1.bits[1] = -1;
  decimal_1.bits[2] = -1;

  s21_decimal decimal_2 = {};
  decimal_2.bits[0] = 6;
  decimal_2.bits[3] = 1 << 16;

  s21_decimal result = {};
  int status = s21_add(decimal_1, decimal_2, &result);

  int test_result = result.bits[0] == -1 &&
                    result.bits[1] == -1 &&
                    result.bits[2] == -1 &&
                    result.bits[3] == 0 &&
                    status == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_s21_add_different_powers) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[1] = (int)0b00000000110101101011011010011010;
  decimal_1.bits[3] = 3 << 16;

  s21_decimal decimal_2 = {};
  decimal_2.bits[1] = (int)0b00001101011001011010101101111100;
  decimal_2.bits[3] = 5 << 16;

  s21_decimal result = {};
  int status = s21_add(decimal_1, decimal_2, &result);

  int test_result = result.bits[0] == 0 &&
                    result.bits[1] == (int)0b01100001010001001111111110100100 &&
                    result.bits[2] == 0 &&
                    result.bits[3] == 5 << 16 &&
                    status == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_s21_add_different_signs) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[1] = (int)0b00000000110101101011011010011010;

  s21_decimal decimal_2 = {};
  decimal_2.bits[1] = (int)0b00001101011001011010101101111100;
  decimal_2.bits[3] = 1 << 31;

  s21_decimal result = {};
  int status = s21_add(decimal_1, decimal_2, &result);

  int test_result = result.bits[0] == 0 &&
                    result.bits[1] == (int)0b00001100100011101111010011100010 &&
                    result.bits[2] == 0 &&
                    result.bits[3] == 1 << 31 &&
                    status == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_s21_add_too_big) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[0] = -1;
  decimal_1.bits[1] = -1;
  decimal_1.bits[2] = -1;

  s21_decimal decimal_2 = {};
  decimal_2.bits[0] = -1;
  decimal_2.bits[1] = -1;
  decimal_2.bits[2] = -1;

  s21_decimal result = {};
  int status = s21_add(decimal_1, decimal_2, &result);

  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_s21_add_too_small) {
  s21_decimal decimal_1 = {};
  decimal_1.bits[0] = -1;
  decimal_1.bits[1] = -1;
  decimal_1.bits[2] = -1;
  decimal_1.bits[3] = 1 << 31;

  s21_decimal decimal_2 = {};
  decimal_2.bits[0] = -1;
  decimal_2.bits[1] = -1;
  decimal_2.bits[2] = -1;
  decimal_2.bits[3] = 1 << 31;

  s21_decimal result = {};
  int status = s21_add(decimal_1, decimal_2, &result);

  ck_assert_int_eq(status, 2);
}
END_TEST

TCase *create_s21_add_tcase(void) {
  TCase *tc_add = tcase_create("s21_add_test");
  tcase_add_test(tc_add, test_s21_add_default);
  tcase_add_test(tc_add, test_s21_add_rounding_down);
  tcase_add_test(tc_add, test_s21_add_rounding_up);
  tcase_add_test(tc_add, test_s21_add_different_powers);
  tcase_add_test(tc_add, test_s21_add_different_signs);
  tcase_add_test(tc_add, test_s21_add_too_big);
  tcase_add_test(tc_add, test_s21_add_too_small);
  return tc_add;
}
