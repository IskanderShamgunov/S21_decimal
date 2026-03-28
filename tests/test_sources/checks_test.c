#include "tests.h"

// int s21_is_zero(s21_decimal value);
START_TEST(test_s21_is_zero_true) {
  s21_decimal decimal = {};
  ck_assert_int_eq(s21_is_zero(decimal), 1);
}
END_TEST

START_TEST(test_s21_is_zero_false) {
  s21_decimal decimal = {};
  decimal.bits[0] = 1;
  ck_assert_int_eq(s21_is_zero(decimal), 0);
}
END_TEST

// arithmetics_status check_overflow(s21_decimal value);
START_TEST(test_check_overflow_true) {
  s21_decimal decimal = {};
  decimal.bits[3] = 56;
  ck_assert_int_eq(check_overflow(decimal), 1);
}
END_TEST

START_TEST(test_check_overflow_false) {
  s21_decimal decimal = {};
  decimal.bits[0] = -1;
  decimal.bits[1] = -1;
  decimal.bits[2] = -1;
  decimal.bits[3] = 1 << 31;
  decimal.bits[3] += 28 << 16;
  ck_assert_int_eq(check_overflow(decimal), 0);
}
END_TEST

// arithmetics_status check_overflow_ext(s21_decimal_ext value);
START_TEST(test_check_overflow_ext_true) {
  s21_decimal_ext decimal_ext = {};
  decimal_ext.decimals[0].bits[3] = 10;
  ck_assert_int_eq(check_overflow_ext(decimal_ext), 1);
}
END_TEST

START_TEST(test_check_overflow_ext_false) {
  s21_decimal_ext decimal_ext = {};
  decimal_ext.decimals[0].bits[0] = -1;
  decimal_ext.decimals[0].bits[1] = -1;
  decimal_ext.decimals[0].bits[2] = -1;
  ck_assert_int_eq(check_overflow_ext(decimal_ext), 0);
}
END_TEST

TCase *create_s21_checks_tcase(void) {
  TCase *tc_checks = tcase_create("s21_checks_test");

  // int s21_is_zero(s21_decimal value);
  tcase_add_test(tc_checks, test_s21_is_zero_true);
  tcase_add_test(tc_checks, test_s21_is_zero_false);

  // arithmetics_status check_overflow(s21_decimal value);
  tcase_add_test(tc_checks, test_check_overflow_true);
  tcase_add_test(tc_checks, test_check_overflow_false);

  // arithmetics_status check_overflow_ext(s21_decimal_ext value);
  tcase_add_test(tc_checks, test_check_overflow_ext_true);
  tcase_add_test(tc_checks, test_check_overflow_ext_false);
  return tc_checks;
}