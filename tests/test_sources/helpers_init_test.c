#include "tests.h"

START_TEST(test_init_s21_decimal) {
  s21_decimal decimal = init_s21_decimal();
  int test_result = decimal.bits[0] == 0 &&
                    decimal.bits[1] == 0 &&
                    decimal.bits[2] == 0 &&
                    decimal.bits[3] == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_init_s21_decimal_ext) {
  s21_decimal_ext decimal_ext = init_s21_decimal_ext();
  int test_result = decimal_ext.decimals[0].bits[0] == 0 &&
                    decimal_ext.decimals[0].bits[1] == 0 &&
                    decimal_ext.decimals[0].bits[2] == 0 &&
                    decimal_ext.decimals[0].bits[3] == 0 &&
                    decimal_ext.decimals[1].bits[0] == 0 &&
                    decimal_ext.decimals[1].bits[1] == 0 &&
                    decimal_ext.decimals[1].bits[2] == 0 &&
                    decimal_ext.decimals[1].bits[3] == 0;
  ck_assert_int_eq(test_result, 1);
}
END_TEST


TCase *create_s21_init_tcase(void) {
  TCase *tc_init = tcase_create("s21_init_test");
  tcase_add_test(tc_init, test_init_s21_decimal);
  tcase_add_test(tc_init, test_init_s21_decimal_ext);
  return tc_init;
}