#include "tests.h"

// int get_bit_ext(const s21_decimal_ext *value, int bit_index);
START_TEST(test_get_bit_ext_normal_one) {
  s21_decimal_ext decimal_ext = {.decimals[0] = {.bits[0] = 16}};
  ck_assert_int_eq(get_bit_ext(&decimal_ext, 4), 1);
}
END_TEST

START_TEST(test_get_bit_ext_normal_zero) {
  s21_decimal_ext decimal_ext = {.decimals[0] = {.bits[0] = 16}};
  ck_assert_int_eq(get_bit_ext(&decimal_ext, 10), 0);
}
END_TEST

START_TEST(test_get_bit_ext_out_of_range) {
  s21_decimal_ext decimal_ext = {.decimals[0] = {.bits[0] = 16}};
  ck_assert_int_eq(get_bit_ext(&decimal_ext, -380), -1);
}
END_TEST

// void set_bit_ext(s21_decimal_ext *value, int bit_value, int bit_index);
START_TEST(test_set_bit_ext_normal_one) {
  s21_decimal_ext decimal_ext = {};
  set_bit_ext(&decimal_ext, 1, 4);
  ck_assert_int_eq(decimal_ext.decimals[0].bits[0], 16);
}
END_TEST

START_TEST(test_set_bit_ext_normal_zero) {
  s21_decimal_ext decimal_ext = {.decimals[0] = {.bits[0] = -1}};
  set_bit_ext(&decimal_ext, 0, 4);
  ck_assert_int_eq(decimal_ext.decimals[0].bits[0], -1 - 16);
}
END_TEST

START_TEST(test_set_bit_ext_out_of_range) {
  s21_decimal_ext decimal_ext = {};
  set_bit_ext(&decimal_ext, 1, -380);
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

// void s21_decimal_ext_shift_left(s21_decimal_ext *value, int shift);
START_TEST(test_s21_decimal_ext_shift_left_normal) {
  s21_decimal_ext decimal_ext = {};
  decimal_ext.decimals[0].bits[0] = (int)0b00000000000000010001000000000001;
  decimal_ext.decimals[0].bits[1] = (int)0b00000000000000000000000011000000;
  decimal_ext.decimals[0].bits[2] = (int)0b10000000000000000000000000000001;
  decimal_ext.decimals[1].bits[0] = (int)0b00000000000000010001000000000001;
  decimal_ext.decimals[1].bits[1] = (int)0b00000000000000000000000011000000;
  decimal_ext.decimals[1].bits[2] = (int)0b10000000000000000000000000000001;
  s21_decimal_ext_shift_left(&decimal_ext, 3);
  int test_result = 
  decimal_ext.decimals[0].bits[0] == (int)0b00000000000010001000000000001000 &&
  decimal_ext.decimals[0].bits[1] == (int)0b00000000000000000000011000000000 &&
  decimal_ext.decimals[0].bits[2] == (int)0b00000000000000000000000000001000 &&
  decimal_ext.decimals[0].bits[3] == (int)0b00000000000000000000000000000100 &&
  decimal_ext.decimals[1].bits[0] == (int)0b00000000000010001000000000001000 &&
  decimal_ext.decimals[1].bits[1] == (int)0b00000000000000000000011000000000 &&
  decimal_ext.decimals[1].bits[2] == (int)0b00000000000000000000000000001000 &&
  decimal_ext.decimals[1].bits[3] == (int)0b00000000000000000000000000000100;
  ck_assert_int_eq(test_result, 1);
}
END_TEST

START_TEST(test_s21_decimal_ext_shift_left_out_of_range) {
  s21_decimal_ext decimal_ext = {};
  decimal_ext.decimals[0].bits[0] = (int)0b00000000000000010001000000000001;
  decimal_ext.decimals[0].bits[1] = (int)0b00000000000000000000000011000000;
  decimal_ext.decimals[0].bits[2] = (int)0b10000000000000000000000000000001;
  decimal_ext.decimals[1].bits[0] = (int)0b00000000000000010001000000000001;
  decimal_ext.decimals[1].bits[1] = (int)0b00000000000000000000000011000000;
  decimal_ext.decimals[1].bits[2] = (int)0b10000000000000000000000000000001;
  s21_decimal_ext_shift_left(&decimal_ext, 400);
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


TCase *create_s21_binary_ext_tcase(void) {
  TCase *tc_binary_ext = tcase_create("s21_binary_ext_test");

  // int get_bit_ext(const s21_decimal_ext *value, int bit_index);
  tcase_add_test(tc_binary_ext, test_get_bit_ext_normal_one);
  tcase_add_test(tc_binary_ext, test_get_bit_ext_normal_zero);
  tcase_add_test(tc_binary_ext, test_get_bit_ext_out_of_range);

  // void set_bit_ext(s21_decimal_ext *value, int bit_value, int bit_index);
  tcase_add_test(tc_binary_ext, test_set_bit_ext_normal_one);
  tcase_add_test(tc_binary_ext, test_set_bit_ext_normal_zero);
  tcase_add_test(tc_binary_ext, test_set_bit_ext_out_of_range);

  // void s21_decimal_ext_shift_left(s21_decimal_ext *value, int shift);
  tcase_add_test(tc_binary_ext, test_s21_decimal_ext_shift_left_normal);
  tcase_add_test(tc_binary_ext, test_s21_decimal_ext_shift_left_out_of_range);
  return tc_binary_ext;
}